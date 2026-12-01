NAME		?=	scop
ENV			?=	$(shell pwd)/thirdparty


PACKAGES	=	GLEW					\
				tbaricault_cli			\
				tbaricault_filesystem	\
				tbaricault_glfwwrapper

TARGETS		=	GLEW::glew				\
				tbaricault::cli			\
				tbaricault::filesystem	\
				tbaricault::glfwwrapper

SRC			=	Camera		\
				main		\
				Mat4		\
				Material	\
				Mesh		\
				Object		\
				Quat		\
				Shader		\
				Texture		\
				Vec2		\
				Vec3		\
				Window


define github_install
	cd tmp; \
	git clone https://github.com/$(1)/$(2).git; \
	cd $(2); \
	cmake -S . -B build -DCMAKE_INSTALL_PREFIX="$(ENV)"; \
	cmake --build build; \
	cmake --install build; \
	cd ../..
endef

define tbaricault_install
	cd tmp; \
	git clone https://github.com/Thomas-Baricault/$(1).git; \
    cd $(1); \
    make install ENV="$(ENV)"; \
	cd ../..
endef


all: build

$(ENV):
	mkdir -p "$(ENV)"

install: $(ENV)
	mkdir -p tmp
	$(call github_install,nemtrif,utfcpp)
	$(call github_install,madler,zlib)
	$(call github_install,pnggroup,libpng)
	$(call github_install,libjpeg-turbo,libjpeg-turbo)
	$(call github_install,glfw,glfw)
	$(call glew_install)
	$(call tbaricault_install,uniconvert)
	$(call tbaricault_install,str)
	$(call tbaricault_install,math)
	$(call tbaricault_install,cli)
	$(call tbaricault_install,colors)
	$(call tbaricault_install,filesystem)
	$(call tbaricault_install,images)
	$(call tbaricault_install,glfwwrapper)
	rm -dfr tmp

uninstall:
	rm -dfr "$(ENV)"

configure:
	@cmake							\
		-B build 					\
		-DNAME="$(NAME)"			\
		-DENV="$(ENV)"				\
		-DPACKAGES="$(PACKAGES)"	\
		-DTARGETS="$(TARGETS)"		\
		-DSRC="$(SRC)"

build: configure
	@cmake --build build
	@cp "build/$(NAME)" "$(NAME)"

clean:
	@rm -dfr build

fclean: clean
	@rm -f "$(NAME)"

re: clean build


.PHONY: all install uninstall configure build clean fclean re


run-42: all
	"./$(NAME)" objects/42.obj textures/sanic.png

run-teapot: all
	"./$(NAME)" objects/teapot.obj textures/sanic.png

run-teapot2: all
	"./$(NAME)" objects/teapot2.obj textures/sanic.png

run-dragon: all
	"./$(NAME)" objects/dragon.obj textures/sanic.png

run-tiger: all
	"./$(NAME)" objects/Tiger_I.obj textures/Tiger_I.png


.PHONY: run-42 run-teapot run-teapot2 run-dragon run-tiger
