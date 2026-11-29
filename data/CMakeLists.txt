
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/org.freewb.desktop.in ${CMAKE_CURRENT_BINARY_DIR}/org.freewb.desktop IMMEDIATE @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/org.freewb.desktop DESTINATION /etc/xdg/autostart )

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/org.freewb.start.sh.in ${CMAKE_CURRENT_BINARY_DIR}/org.freewb.start.sh IMMEDIATE @ONLY)
install(PROGRAMS ${CMAKE_CURRENT_BINARY_DIR}/org.freewb.start.sh DESTINATION ${FREEWB_INSTALL_BINDIR}/)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/org.freewb.panel.service.in ${CMAKE_CURRENT_BINARY_DIR}/org.freewb.panel.service IMMEDIATE @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/org.freewb.panel.service DESTINATION ${FREEWB_INSTALL_DATADIR}/dbus-1/services)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/org.freewb.settings.desktop.in ${CMAKE_CURRENT_BINARY_DIR}/org.freewb.settings.desktop IMMEDIATE @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/org.freewb.settings.desktop DESTINATION ${FREEWB_INSTALL_DATADIR}/applications)

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/dict DESTINATION ${FREEWB_INSTALL_PKGDATADIR}/data)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/mb DESTINATION ${FREEWB_INSTALL_PKGDATADIR}/data)

# 简繁转换词典改用系统 libopencc-data 的数据（架构无关），不再捆绑 libs/Linux 下的 .ocd2。
set(OPENCC_SYSTEM_DATA_DIR "/usr/share/opencc" CACHE PATH "OpenCC dictionary data directory (libopencc-data)")
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/s2t/s2t.json.in ${CMAKE_CURRENT_BINARY_DIR}/s2t.json IMMEDIATE @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/s2t.json DESTINATION ${FREEWB_INSTALL_PKGDATADIR}/s2t)

install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/quick_table.txt DESTINATION ${FREEWB_INSTALL_PKGDATADIR}/data)
