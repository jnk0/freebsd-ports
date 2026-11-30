--- fdbserver/storageserver.actor.cpp.orig	2026-09-24 20:17:14 UTC
+++ fdbserver/storageserver.actor.cpp
@@ -115,7 +115,13 @@
 #include "flow/Trace.h"
 #include "flow/Util.h"
 #include "flow/genericactors.actor.h"
+#ifdef WITH_ROCKSDB
 #include "fdbserver/FDBRocksDBVersion.h"
+#else
+#define FDB_ROCKSDB_MAJOR 0
+#define FDB_ROCKSDB_MINOR 0
+#define FDB_ROCKSDB_PATCH 0
+#endif
 
 #include "flow/actorcompiler.h" // This must be the last #include.
 
