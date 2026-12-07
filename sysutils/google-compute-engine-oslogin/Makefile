PORTNAME=	google-compute-engine-oslogin
DISTVERSION=	20261204.00
CATEGORIES=	sysutils

MAINTAINER=	ports@FreeBSD.org
COMMENT=	OS Login Guest Environment for Google Compute Engine
WWW=		https://github.com/GoogleCloudPlatform/guest-oslogin

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

LIB_DEPENDS=	libcurl.so:ftp/curl \
		libjson-c.so:devel/json-c
RUN_DEPENDS=	gsed:textproc/gsed \
		${LOCALBASE}/lib/pam_mkhomedir.so:security/pam_mkhomedir

USES=		compiler:c++11-lang cpe gmake localbase:ldflags
USE_GITHUB=	yes
GH_ACCOUNT=	GoogleCloudPlatform
GH_PROJECT=	guest-oslogin
# google_oslogin_control was removed upstream in 2021, but
# sysutils/py-google-compute-engine still runs it, so keep installing
# it from the last release that shipped it.
GH_TUPLE=	GoogleCloudPlatform:guest-oslogin:5a710bb:legacy/legacy
USE_LDCONFIG=	yes

CPE_VENDOR=	google
CPE_PRODUCT=	guest-oslogin

MAKE_ARGS=	CPPFLAGS="-I. -Iinclude -I${LOCALBASE}/include/json-c -I${LOCALBASE}/include" \
		LDLIBS="-L${LOCALBASE}/lib -lcurl -ljson-c" \
		VERSION=${DISTVERSION}

PLIST_SUB=	DISTVERSION=${DISTVERSION}

_BINARIES=	google_authorized_keys google_authorized_keys_sk \
		google_authorized_principals google_oslogin_nss_cache
_NSS_MODULES=	nss_cache_oslogin nss_oslogin

do-install:
	${INSTALL_PROGRAM} ${_BINARIES:S|^|${WRKSRC}/src/|} \
		${STAGEDIR}${PREFIX}/bin
	${INSTALL_SCRIPT} ${WRKSRC}/legacy/google_oslogin_control \
		${STAGEDIR}${PREFIX}/bin
.for m in ${_NSS_MODULES}
	${INSTALL_LIB} ${WRKSRC}/src/lib${m}-${DISTVERSION}.so \
		${STAGEDIR}${PREFIX}/lib
	${RLN} ${STAGEDIR}${PREFIX}/lib/lib${m}-${DISTVERSION}.so \
		${STAGEDIR}${PREFIX}/lib/lib${m}.so.2
	${RLN} ${STAGEDIR}${PREFIX}/lib/lib${m}-${DISTVERSION}.so \
		${STAGEDIR}${PREFIX}/lib/${m}.so.1
.endfor
	${INSTALL_LIB} ${WRKSRC}/src/pam_oslogin_admin.so \
		${WRKSRC}/src/pam_oslogin_login.so ${STAGEDIR}${PREFIX}/lib
	${INSTALL_MAN} ${WRKSRC}/man/nss-cache-oslogin.8 \
		${WRKSRC}/man/nss-oslogin.8 ${STAGEDIR}${PREFIX}/share/man/man8
	${RLN} ${STAGEDIR}${PREFIX}/share/man/man8/nss-cache-oslogin.8 \
		${STAGEDIR}${PREFIX}/share/man/man8/libnss_cache_oslogin.so.2.8
	${RLN} ${STAGEDIR}${PREFIX}/share/man/man8/nss-oslogin.8 \
		${STAGEDIR}${PREFIX}/share/man/man8/libnss_oslogin.so.2.8

.include <bsd.port.mk>
