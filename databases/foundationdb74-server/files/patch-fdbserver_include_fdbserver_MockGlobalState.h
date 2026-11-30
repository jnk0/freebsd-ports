--- fdbserver/include/fdbserver/MockGlobalState.h.orig	2026-09-24 20:17:14 UTC
+++ fdbserver/include/fdbserver/MockGlobalState.h
@@ -226,6 +226,11 @@ protected:
 
 class MockGlobalStateImpl;
 
+// <machine/param.h> on FreeBSD defines MACHINE as a macro
+#ifdef MACHINE
+#undef MACHINE
+#endif
+
 namespace mock {
 // This struct is only used in mock DD. For convenience of tracking the cluster topology and generating correct process
 // locality
