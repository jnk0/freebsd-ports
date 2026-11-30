--- fdbserver/RocksDBCheckpointUtils.actor.cpp.orig	2026-09-24 20:17:14 UTC
+++ fdbserver/RocksDBCheckpointUtils.actor.cpp
@@ -36,7 +36,9 @@
 #include "fdbserver/MutationTracking.h"
 #include "fdbclient/StorageCheckpoint.h"
 #include "fdbserver/CoroFlow.h"
+#ifdef WITH_ROCKSDB
 #include "fdbserver/FDBRocksDBVersion.h"
+#endif
 #include "fdbserver/Knobs.h"
 #include "flow/IThreadPool.h"
 #include "flow/ThreadHelper.actor.h"
