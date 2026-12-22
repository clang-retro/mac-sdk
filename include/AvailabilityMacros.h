/* AvailabilityMacros.h: the Mac OS X release macros that the Core
 * Foundation headers use. Part of clang-retro mac-sdk (Apache-2.0 WITH
 * LLVM-exception).
 *
 * CarbonLib has the Core Foundation of Mac OS X 10.2. The headers thus
 * declare the interface of 10.2 and before. The release marks are empty:
 * a call that CarbonLib does not export is marked unavailable in its
 * header (tools/import-cf.py).
 */
#ifndef __AVAILABILITYMACROS__
#define __AVAILABILITYMACROS__

#define MAC_OS_X_VERSION_10_0 1000
#define MAC_OS_X_VERSION_10_1 1010
#define MAC_OS_X_VERSION_10_2 1020
#define MAC_OS_X_VERSION_10_3 1030
#define MAC_OS_X_VERSION_10_4 1040
#define MAC_OS_X_VERSION_10_5 1050
#define MAC_OS_X_VERSION_10_6 1060

#ifndef MAC_OS_X_VERSION_MIN_REQUIRED
#define MAC_OS_X_VERSION_MIN_REQUIRED MAC_OS_X_VERSION_10_0
#endif
#ifndef MAC_OS_X_VERSION_MAX_ALLOWED
#define MAC_OS_X_VERSION_MAX_ALLOWED MAC_OS_X_VERSION_10_2
#endif

#define AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER
#define AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER
#define AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER
#define AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER
#define AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER
#define AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER
#define AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER
#define DEPRECATED_ATTRIBUTE __attribute__((__deprecated__))

#endif
