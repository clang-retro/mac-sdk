/* jni.h: a small stand-in for the Java Native Interface header of the
   Mac OS Runtime for Java SDK, for tests/all.c. It gives only the types
   that <JManager.h> uses, with the names of the JNI specification. */
#ifndef JNI_VERSION_1_1
#define JNI_VERSION_1_1 0x00010001
typedef struct _jobject *jobject;
typedef jobject jclass;
typedef jobject jstring;
typedef struct _jmethodID *jmethodID;
typedef union jvalue {
    long i;
    long long j;
    double d;
    jobject l;
} jvalue;
typedef struct JNIEnv_ JNIEnv;
#endif
