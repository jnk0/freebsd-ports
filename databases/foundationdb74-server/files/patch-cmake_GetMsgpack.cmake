--- cmake/GetMsgpack.cmake.orig	2026-09-24 20:17:14 UTC
+++ cmake/GetMsgpack.cmake
@@ -1,6 +1,6 @@
 find_package(msgpack 3.3.0 EXACT QUIET CONFIG)
 find_package(msgpackc-cxx 4.0.0...<6 QUIET CONFIG)
-find_package(msgpack-cxx 6 QUIET CONFIG)
+find_package(msgpack-cxx QUIET CONFIG)
 
 add_library(msgpack INTERFACE)
 
