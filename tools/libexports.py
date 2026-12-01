#!/usr/bin/env python3
"""List the PEF exports of the shared libraries on a classic Mac OS disk image.

    python3 tools/libexports.py IMAGE > exports.tsv

IMAGE is a CD or disk image with an HFS volume, such as the Mac OS 9.2.1
CD. The tool reads the HFS catalog directly and reads only the files that
hold PowerPC code, so it uses little memory. Each output line has the
file's path, its file type, the offset of the PEF container in the data
fork, the fragment name from the 'cfrg' resource, the fragment usage, the
PEF symbol class and the symbol name, separated by tabs.

tools/completeness.py --image IMAGE runs this tool and writes
data/toolbox-exports.tsv from its output.
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pefglue  # noqa: E402

# File types that can hold PowerPC code fragments.
CODE_TYPES = (b"shlb", b"libr", b"INIT", b"cdev", b"appe", b"ndrv", b"thng")


def hfs_parts(fh):
    """Return the byte offset of each HFS partition in the image fh."""
    fh.seek(0)
    head = fh.read(512 * 64)
    out = []
    if head[0:2] == b"ER" and head[512:514] == b"PM":
        n = struct.unpack(">I", head[516:520])[0]
        for i in range(1, n + 1):
            e = head[512 * i:512 * (i + 1)]
            if e[48:80].split(b"\0")[0] == b"Apple_HFS":
                out.append(struct.unpack(">I", e[8:12])[0] * 512)
    if not out and head[1024:1026] == b"BD":
        out.append(0)
    return out


class Hfs:
    """A read-only HFS volume at byte offset off of the open image fh."""

    def __init__(self, fh, off):
        """Read the master directory block and the catalog file."""
        self.fh, self.off = fh, off
        fh.seek(off + 1024)
        mdb = fh.read(512)
        if mdb[0:2] != b"BD":
            raise ValueError("no HFS volume")
        self.blk = struct.unpack(">I", mdb[20:24])[0]
        self.first = struct.unpack(">H", mdb[28:30])[0] * 512
        size = struct.unpack(">I", mdb[146:150])[0]
        self.catalog = self.read_fork(mdb[150:162], size)

    def read_fork(self, ext, size):
        """Read a fork of size bytes from its first three extents.

        A fork with more extents comes back short; the caller checks it.
        """
        out = bytearray()
        for i in range(3):
            start, count = struct.unpack(">HH", ext[4 * i:4 * i + 4])
            if count:
                self.fh.seek(self.off + self.first + start * self.blk)
                out += self.fh.read(count * self.blk)
        return bytes(out[:size])

    def records(self):
        """Yield (key, data) for each leaf record of the catalog B-tree."""
        cat = self.catalog
        nsize = struct.unpack(">H", cat[32:34])[0]
        node = struct.unpack(">I", cat[24:28])[0]
        while node:
            n = cat[node * nsize:(node + 1) * nsize]
            nrec = struct.unpack(">H", n[10:12])[0]
            for r in range(nrec):
                ro = struct.unpack(">H", n[nsize - 2 * (r + 1):nsize - 2 * r])[0]
                klen = n[ro]
                d = ro + 1 + klen
                d += d & 1
                yield n[ro:ro + 1 + klen], n[d:]
            node = struct.unpack(">I", n[0:4])[0]

    def files(self):
        """Yield (path, type, data extents, data size, resource extents,
        resource size) for each file on the volume."""
        dirs, files = {}, []
        for key, d in self.records():
            par = struct.unpack(">I", key[2:6])[0]
            name = key[7:7 + key[6]].decode("mac_roman")
            if d[0] == 1:
                dirs[struct.unpack(">I", d[6:10])[0]] = (par, name)
            elif d[0] == 2:
                files.append((par, name, d[4:8], d[74:86],
                              struct.unpack(">I", d[26:30])[0],
                              d[86:98], struct.unpack(">I", d[36:40])[0]))

        def path(i):
            """Return the path of the folder with the ID i."""
            p = []
            while i in dirs:
                i, nm = dirs[i]
                p.append(nm)
            return ":".join(reversed(p))
        for par, name, typ, ext, size, rext, rsize in files:
            yield path(par) + ":" + name, typ, ext, size, rext, rsize


def resources(rf, want):
    """Return the data of each resource of the type want in the fork rf."""
    out = []
    if len(rf) < 16:
        return out
    doff, moff = struct.unpack(">II", rf[0:8])
    m = rf[moff:]
    t = m[struct.unpack(">H", m[24:26])[0]:]
    for i in range(struct.unpack(">H", t[0:2])[0] + 1):
        e = t[2 + 8 * i:10 + 8 * i]
        if e[0:4] != want:
            continue
        n, ro = struct.unpack(">HH", e[4:8])
        for j in range(n + 1):
            r = t[ro + 12 * j:ro + 12 * j + 12]
            o = doff + (struct.unpack(">I", r[4:8])[0] & 0xFFFFFF)
            ln = struct.unpack(">I", rf[o:o + 4])[0]
            out.append(rf[o + 4:o + 4 + ln])
    return out


def cfrg_names(rf):
    """Map data fork offsets to (fragment name, usage) from the 'cfrg'
    resource in the resource fork rf. Only PowerPC fragments are kept."""
    out = {}
    for c in resources(rf, b"cfrg"):
        n = struct.unpack(">I", c[28:32])[0]
        p = 32
        for _ in range(n):
            arch = c[p:p + 4]
            usage, where = c[p + 22], c[p + 23]
            off = struct.unpack(">I", c[p + 24:p + 28])[0]
            msize = struct.unpack(">H", c[p + 40:p + 42])[0]
            name = c[p + 43:p + 43 + c[p + 42]].decode("mac_roman")
            if arch == b"pwpc" and where == 1:
                out[off] = (name, usage)
            p += msize
    return out


def scan(image, out=sys.stdout, only=None):
    """Write one line for each export of each PEF container in image.

    With only set, read only the files whose path contains that text.
    """
    fh = open(image, "rb")
    for off in hfs_parts(fh):
        v = Hfs(fh, off)
        for p, typ, ext, size, rext, rsize in v.files():
            if size < 8 or size > 64 << 20 or (only and only not in p):
                continue
            start = struct.unpack(">H", ext[0:2])[0]
            fh.seek(off + v.first + start * v.blk)
            if (fh.read(8) != b"Joy!peff" and typ not in CODE_TYPES
                    and ":System Folder:" not in p):
                continue
            data = v.read_fork(ext, size)
            if len(data) < size:
                print(f"# {p}: data fork has more than 3 extents", file=sys.stderr)
            try:
                names = cfrg_names(v.read_fork(rext, rsize))
            except (IndexError, struct.error) as e:
                print(f"# {p}: cfrg: {e}", file=sys.stderr)
                names = {}
            t = typ.decode("mac_roman", "replace")
            i = data.find(b"Joy!peff")
            while i >= 0:
                fn, use = names.get(i, ("?", -1))
                try:
                    pef = pefglue.Pef(data[i:])
                except Exception as e:  # compressed or damaged containers
                    print(f"# {p}@{i}: {e!r}", file=sys.stderr)
                else:
                    for name, (cls, _s, _v) in sorted(pef.exports.items()):
                        out.write(f"{p}\t{t}\t{i}\t{fn}\t{use}\t{cls}\t{name}\n")
                i = data.find(b"Joy!peff", i + 1)


if __name__ == "__main__":
    scan(sys.argv[1])
