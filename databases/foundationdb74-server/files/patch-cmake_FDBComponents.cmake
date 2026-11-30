--- cmake/FDBComponents.cmake.orig	2026-09-24 20:17:14 UTC
+++ cmake/FDBComponents.cmake
@@ -28,7 +28,7 @@ set(CMAKE_REQUIRED_INCLUDES ${OPENSSL_IN
 # Statically link OpenSSL to FDB, see
 #    https://cmake.org/cmake/help/v3.24/module/FindOpenSSL.html
 # Without the flags, OpenSSL is dynamically linked.
-set(OPENSSL_USE_STATIC_LIBS TRUE)
+set(OPENSSL_USE_STATIC_LIBS FALSE)
 if (WIN32)
   set(OPENSSL_MSVC_STATIC_RT ON)
 endif()
@@ -183,7 +183,7 @@ set(WITH_LIBURING OFF CACHE BOOL "Build
 # TOML11
 ################################################################################
 
-find_package(toml11 3.8.1 EXACT CONFIG)
+find_package(toml11 CONFIG REQUIRED)
 if(NOT toml11_FOUND)
   include(FetchContent)
   FetchContent_Declare(
