/* jri.h: a small stand-in for the Java Runtime Interface header of the
   Mac OS Runtime for Java SDK, for tests/all.c. It gives only the types
   that <JManager.h> uses. */
#ifndef JRI_H
#define JRI_H
typedef void *jref;
typedef long JRIMethodID;
typedef long JRIClassID;
typedef union JRIValue {
    long i;
    long long l;
    double d;
    jref r;
} JRIValue;
#endif
