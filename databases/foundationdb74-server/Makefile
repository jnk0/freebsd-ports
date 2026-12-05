PORTNAME?=	foundationdb
DISTVERSION=	7.4.8
CATEGORIES?=	databases
MASTER_SITES=	SF/boost/boost/${BOOST_VERSION}:boost
PKGNAMESUFFIX=	${_FDB_SERIES}-${_COMPONENT}
DISTFILES=	boost_${BOOST_VERSION_UNDER}${EXTRACT_SUFX}:boost

MAINTAINER=	jsi@jules.de
COMMENT?=	Distributed transactional key-value store (server)
WWW=		https://www.foundationdb.org/

LICENSE=	Apache-2.0
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=	aarch64 amd64
ONLY_FOR_ARCHS_REASON=	not yet ported to anything else

BUILD_DEPENDS=	${PYTHON_PKGNAMEPREFIX}Jinja2>0:devel/py-Jinja2@${PY_FLAVOR} \
		bash:shells/bash \
		msgpack-cxx>0:devel/msgpack-cxx \
		toml11>4.0.0:devel/toml11
LIB_DEPENDS=	libeio.so:devel/libeio \
		libfmt.so:devel/libfmt
.if !defined(_CLIENT_ONLY)
RUN_DEPENDS=	${PORTNAME}${_FDB_SERIES}-client>=${DISTVERSION}:databases/${PORTNAME}${_FDB_SERIES}-client
.endif

USES=		cmake compiler:c++20-lang llvm mono:build python:build \
		shebangfix ssl
USE_GITHUB=	yes
GH_ACCOUNT=	apple
.if defined(_CLIENT_ONLY)
USE_LDCONFIG=	yes
.else
USE_RC_SUBR=	foundationdb
.endif

SHEBANG_FILES=	bindings/c/generate_asm.py

CMAKE_ARGS=	-DBOOST_SOURCE_DIR=${WRKDIR}/boost_${BOOST_VERSION_UNDER} \
		-DOPENSSL_ROOT_DIR=${OPENSSLLIB}
CMAKE_OFF=	BUILD_DOCUMENTATION BUILD_GO_BINDING BUILD_JAVA_BINDING \
		BUILD_PYTHON_BINDING BUILD_RUBY_BINDING USE_DTRACE \
		USE_JEMALLOC WITH_GRPC WITH_ROCKSDB

MAKE_ENV=	MONO_REGISTRY_PATH=${WRKDIR}/registry

CONFLICTS_BUILD=	boost-libs
CONFLICTS_INSTALL=	${PORTNAME}[0-9]*-${_COMPONENT}

.if !defined(_CLIENT_ONLY)
SUB_FILES=	foundationdb.conf pkg-message
.endif
SUB_LIST=	${SUB_FDB}

FOUNDATIONDB_USER?=	${PORTNAME}
FOUNDATIONDB_GROUP?=	${PORTNAME}
FOUNDATIONDB_DBDIR?=	/var/db/${PORTNAME}
FOUNDATIONDB_LOGDIR?=	/var/log/${PORTNAME}

# Bundle last supported Boost release
BOOST_VERSION=		1.86.0
BOOST_VERSION_UNDER=	${BOOST_VERSION:C/\./_/g}

SUB_FDB=	FOUNDATIONDB_USER=${FOUNDATIONDB_USER} \
		FOUNDATIONDB_GROUP=${FOUNDATIONDB_GROUP} \
		FOUNDATIONDB_DBDIR=${FOUNDATIONDB_DBDIR} \
		FOUNDATIONDB_LOGDIR=${FOUNDATIONDB_LOGDIR}

_COMPONENT?=	server
_FDB_SERIES=	${DISTVERSION:R:S/.//}

.if ${FOUNDATIONDB_USER} == ${PORTNAME}
USERS=		${FOUNDATIONDB_USER}
.endif
.if ${FOUNDATIONDB_GROUP} == ${PORTNAME}
GROUPS=		${FOUNDATIONDB_GROUP}
.endif

PLIST=		${PKGDIR}/pkg-plist-${_COMPONENT}
PLIST_SUB=	${SUB_FDB}

do-install:
	@${MKDIR} ${STAGEDIR}${ETCDIR}
.if !defined(_CLIENT_ONLY)
	${MKDIR} ${STAGEDIR}${FOUNDATIONDB_DBDIR}
	${MKDIR} ${STAGEDIR}${FOUNDATIONDB_LOGDIR}
	${INSTALL_DATA} ${WRKDIR}/foundationdb.conf \
		${STAGEDIR}${ETCDIR}/foundationdb.conf.sample
.  for f in fdbserver fdbmonitor
	${INSTALL_PROGRAM} ${WRKDIR}/.build/bin/${f} \
		${STAGEDIR}${PREFIX}/sbin/
.  endfor
.else # _CLIENT_ONLY
	${MKDIR} ${STAGEDIR}${PREFIX}/include/foundationdb
	${MKDIR} ${STAGEDIR}${PREFIX}/lib/foundationdb/backup_agent
	${INSTALL_PROGRAM} ${WRKDIR}/.build/bin/fdbcli \
		${STAGEDIR}${PREFIX}/bin/
.  for l in libfdb_c.so libfdb_c_shim.so
	${INSTALL_LIB} ${WRKDIR}/.build/lib/${l} \
		${STAGEDIR}${PREFIX}/lib/
.  endfor
.  for i in fdb_c.h fdb_c_internal.h fdb_c_shim.h fdb_c_types.h
	${INSTALL_DATA} ${WRKSRC}/bindings/c/foundationdb/${i} \
		${STAGEDIR}${PREFIX}/include/foundationdb/
.  endfor
.  for i in fdb_c_apiversion.g.h fdb_c_options.g.h
	${INSTALL_DATA} ${WRKDIR}/.build/bindings/c/foundationdb/${i} \
		${STAGEDIR}${PREFIX}/include/foundationdb/
.  endfor
	${INSTALL_DATA} ${WRKSRC}/fdbclient/vexillographer/fdb.options \
		${STAGEDIR}${PREFIX}/include/foundationdb/
	${INSTALL_PROGRAM} ${WRKDIR}/.build/bin/fdbbackup \
		${STAGEDIR}${PREFIX}/lib/foundationdb/backup_agent/backup_agent
.  for s in fdbbackup fdbrestore fdbdr dr_agent
	${RLN} ${STAGEDIR}${PREFIX}/lib/foundationdb/backup_agent/backup_agent \
		${STAGEDIR}${PREFIX}/bin/${s}
.  endfor
.endif # _CLIENT_ONLY

.include <bsd.port.mk>
