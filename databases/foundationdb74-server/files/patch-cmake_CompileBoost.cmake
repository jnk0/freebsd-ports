--- cmake/CompileBoost.cmake.orig	2026-09-24 20:17:14 UTC
+++ cmake/CompileBoost.cmake
@@ -78,6 +78,8 @@ function(compile_boost)
   endif()
   set(BOOST_INSTALL_DIR "${CMAKE_BINARY_DIR}/boost_install")
   ExternalProject_add("${COMPILE_BOOST_TARGET}Project"
+    SOURCE_DIR         ${BOOST_SOURCE_DIR}
+    DOWNLOAD_COMMAND   ""
     URL                ${BOOST_SRC_URL}
     URL_HASH           ${BOOST_SRC_SHA}
     CONFIGURE_COMMAND  ${BOOTSTRAP_COMMAND}
