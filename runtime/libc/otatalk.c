/* Open Transport on PowerPC: the AppleTalk services calls that Apple's
 * OpenTptATalkPPC.o supplied.
 *
 * OTATalkConfigCreateLib exports the open calls only as "Priv" forms,
 * which take the address of the program's client record (see ot.c). The
 * other AppleTalk calls (OTATalkGetMyZone, OTSetNBPName, ...) go
 * directly to that library. This file is separate from ot.c, so that
 * only a program that opens AppleTalk services imports from it. A
 * Carbon program uses the "InContext" calls of CarbonLib instead.
 *
 * Copyright (C) clang-retro contributors.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception */
#if defined(__powerpc__) && !TARGET_API_MAC_CARBON
#include <Multiverse.h>
#include <OpenTransport.h>
#include <OpenTptAppleTalk.h>

#define PRIV(ret, name, args) extern ret name args __asm__("__imp_" #name) __attribute__((weak))
PRIV(ATSvcRef, OTOpenAppleTalkServicesPriv,
     (OTConfigurationRef cfig, OTOpenFlags oflag, OSStatus *err, void *client));
PRIV(OSStatus, OTAsyncOpenAppleTalkServicesPriv,
     (OTConfigurationRef cfig, OTOpenFlags oflag, OTNotifyUPP proc, void *contextPtr, void *client));

void *__ot_client(void);

/* Opens the AppleTalk services provider and waits until it is open.
   Gives NULL and sets *err to kOTNotFoundErr when the library is not
   present. */
ATSvcRef OTOpenAppleTalkServices(OTConfigurationRef cfig, OTOpenFlags oflag, OSStatus *err) {
  if (!OTOpenAppleTalkServicesPriv) {
    if (err)
      *err = kOTNotFoundErr;
    return NULL;
  }
  return OTOpenAppleTalkServicesPriv(cfig, oflag, err, __ot_client());
}

/* Opens the AppleTalk services provider; proc gets T_OPENCOMPLETE.
   Gives kOTNotFoundErr when the library is not present. */
OSStatus OTAsyncOpenAppleTalkServices(OTConfigurationRef cfig, OTOpenFlags oflag, OTNotifyUPP proc,
                                      void *contextPtr) {
  if (!OTAsyncOpenAppleTalkServicesPriv)
    return kOTNotFoundErr;
  return OTAsyncOpenAppleTalkServicesPriv(cfig, oflag, proc, contextPtr, __ot_client());
}
#endif
