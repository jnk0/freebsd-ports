--- cmake/GetFmt.cmake.orig	2026-09-24 20:17:14 UTC
+++ cmake/GetFmt.cmake
@@ -1,4 +1,4 @@
-find_package(fmt 11.1.4 EXACT CONFIG)
+find_package(fmt 11.1.4 CONFIG REQUIRED)
 
 if(NOT fmt_FOUND)
   include(FetchContent)
