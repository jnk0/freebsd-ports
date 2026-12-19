PORTNAME=	lua-resty-jwt
DISTVERSIONPREFIX=v
DISTVERSION=	0.4.0
CATEGORIES=	security

MAINTAINER=	netchild@FreeBSD.org
COMMENT=	JWT for OpenResty / ngx_lua
WWW=		https://github.com/cdbattags/lua-resty-jwt

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

RUN_DEPENDS=	luajit-openresty>=2.1:lang/luajit-openresty \
		lua51-cjson>0:devel/lua-cjson@lua51 \
		${LUA_MODSHAREDIR}/resty/openssl.lua:security/lua-resty-openssl \
		${LUA_MODSHAREDIR}/resty/random.lua:devel/lua-resty-string

USE_GITHUB=	yes
GH_ACCOUNT=	cdbattags

DOCSDIR=	${PREFIX}/share/doc/lua${LUA_VER_STR}/${PORTNAME}
NO_ARCH=	yes
NO_BUILD=	yes

LUA_MODSHAREDIR=${LOCALBASE}/share/lua/5.1

PLIST_DIRS=	${LUA_MODSHAREDIR}/resty/jwt
PLIST_FILES=	${LUA_MODSHAREDIR}/resty/evp.lua \
		${LUA_MODSHAREDIR}/resty/jwt-validators.lua \
		${LUA_MODSHAREDIR}/resty/jwt-zlib.lua \
		${LUA_MODSHAREDIR}/resty/jwt.lua \
		${LUA_MODSHAREDIR}/resty/jwt/jwk.lua \
		${LUA_MODSHAREDIR}/resty/utils.lua

PORTDOCS=	CHANGELOG.md README.md

OPTIONS_DEFINE=	DOCS

do-install:
	@${MKDIR} ${STAGEDIR}${LUA_MODSHAREDIR}
	@(cd ${WRKSRC}/lib && ${COPYTREE_SHARE} . ${STAGEDIR}${LUA_MODSHAREDIR} "-name *\.lua")

do-install-DOCS-on:
	@${MKDIR} ${STAGEDIR}${DOCSDIR}
	${INSTALL_DATA} ${PORTDOCS:S|^|${WRKSRC}/|} ${STAGEDIR}${DOCSDIR}

.include <bsd.port.mk>
