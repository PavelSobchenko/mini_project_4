FILE(GLOB_RECURSE app_sources
	${CMAKE_CURRENT_SOURCE_DIR}/*.c
	${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/*.S
)

idf_component_register(
	SRCS ${app_sources}
	INCLUDE_DIRS "."
	EMBED_TXTFILES "pages/settings_page.html"
)
