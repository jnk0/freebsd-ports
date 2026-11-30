--- flow/include/flow/Platform.h.orig	2026-09-24 20:17:14 UTC
+++ flow/include/flow/Platform.h
@@ -517,12 +517,12 @@ inline static uint64_t timestampCounter(
 
 #ifdef __FreeBSD__
 #if !(__has_builtin(__rdtsc))
+#if defined(__amd64__)
 inline static uint64_t __rdtsc() {
 	uint64_t lo, hi;
 	asm("rdtsc" : "=a"(lo), "=d"(hi));
 	return (lo | (hi << 32));
 }
-#endif
 #elif defined(__powerpc64__) || defined(__ppc64__)
 inline static uint64_t __rdtsc() {
 	uint64_t tb;
@@ -530,6 +530,8 @@ inline static uint64_t __rdtsc() {
 	return tb;
 }
 #endif
+#endif
+#endif
 
 #if defined(__linux__)
 #include <features.h>
