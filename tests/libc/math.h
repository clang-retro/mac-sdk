/* math.h: a stand-in for the C library header, for the QuickDraw 3D
   headers in tests/all.c. It declares the calls that the QuickDraw 3D
   macros use. */
#ifdef __cplusplus
extern "C" {
#endif
double sqrt(double);
double sin(double);
double cos(double);
#ifdef __cplusplus
}
#endif
