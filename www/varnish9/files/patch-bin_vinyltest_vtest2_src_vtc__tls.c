--- bin/vinyltest/vtest2/src/vtc_tls.c.orig	2026-09-21 23:11:32 UTC
+++ bin/vinyltest/vtest2/src/vtc_tls.c
@@ -19,6 +19,7 @@
 #include <openssl/ocsp.h>
 #include <openssl/x509v3.h>
 
+#include <sys/socket.h>
 #include <arpa/inet.h>
 
 #include "vtc.h"
