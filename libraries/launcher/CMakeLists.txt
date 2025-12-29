cmake_minimum_required(VERSION 3.15)
project(launcher Java)
find_package(Java 1.7 REQUIRED COMPONENTS Development)

include(UseJava)
set(CMAKE_JAVA_JAR_ENTRY_POINT org.xoperrclient.EntryPoint)
set(CMAKE_JAVA_COMPILE_FLAGS -target 7 -source 7)

set(SRC
    org/xoperrclient/EntryPoint.java
    org/xoperrclient/launcher/Launcher.java
    org/xoperrclient/launcher/impl/AbstractLauncher.java
    org/xoperrclient/launcher/impl/StandardLauncher.java
    org/xoperrclient/exception/ParameterNotFoundException.java
    org/xoperrclient/exception/ParseException.java
    org/xoperrclient/utils/Parameters.java
    org/xoperrclient/utils/ReflectionUtils.java
    org/xoperrclient/utils/logging/Level.java
    org/xoperrclient/utils/logging/Log.java
    org/xoperrclient/legacy/LegacyProxy.java
)

set(LEGACY_SRC
    legacy/org/xoperrclient/legacy/LegacyFrame.java
    legacy/org/xoperrclient/legacy/LegacyLauncher.java
    legacy/org/xoperrclient/legacy/fix/online/Handler.java
    legacy/org/xoperrclient/legacy/fix/online/OnlineFixes.java
    legacy/org/xoperrclient/legacy/fix/online/OnlineModeFix.java
    legacy/org/xoperrclient/legacy/fix/online/SkinFix.java
    legacy/org/xoperrclient/legacy/utils/Base64.java
    legacy/org/xoperrclient/legacy/utils/api/MojangApi.java
    legacy/org/xoperrclient/legacy/utils/api/Texture.java
    legacy/org/xoperrclient/legacy/utils/json/JsonParseException.java
    legacy/org/xoperrclient/legacy/utils/json/JsonParser.java
    legacy/org/xoperrclient/legacy/utils/url/ByteArrayUrlConnection.java
    legacy/org/xoperrclient/legacy/utils/url/UrlUtils.java
    legacy/net/minecraft/Launcher.java
    legacy/org/xoperrclient/legacy/LegacyProxy.java
)

add_jar(NewLaunch ${SRC})
add_jar(NewLaunchLegacy ${LEGACY_SRC} INCLUDE_JARS NewLaunch)
install_jar(NewLaunch "${JARS_DEST_DIR}")
install_jar(NewLaunchLegacy "${JARS_DEST_DIR}")
