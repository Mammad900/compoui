cc = meson.get_compiler('c')

gl_dep = dependency('gl', required: host_machine.system() != 'windows')
glu_dep = dependency('glu', required: host_machine.system() != 'windows')

if host_machine.system() == 'windows'
  gl_dep = cc.find_library('opengl32', required: true)
  glu_dep = cc.find_library('glu32', required: true)
endif

deps = [
  gl_dep,
  glu_dep,
  dependency('freetype2', default_options: ['zlib=none']),
  dependency('glm', fallback: ['glm', 'glm_dep']),
]

dl_dep = dependency('dl', required: false)
if dl_dep.found()
  deps += dl_dep
endif

lib_compoui = static_library(
  'compoui',
  [
    'glad/glad.c',
    'cui.cpp',
    'hitbox.cpp',
    'texture.cpp',
    'fbo.cpp',
    'util/shader.cpp',
    'font/font.cpp',
    'elements/primitive/primitive.cpp',
    'elements/primitive/shape.cpp',
    'elements/primitive/fill.cpp',
    'elements/primitive/image.cpp',
    'elements/primitive/text.cpp',
    'elements/primitive/border.cpp',
    'elements/primitive/shape-fill.cpp',
    'elements/primitive/shadow.cpp',
    'filter/filter.cpp',
    'filter/identity.cpp',
    'filter/opacity.cpp',
    'filter/blur.cpp',
    'shape/rectangle.cpp',
    'shape/roundedrect.cpp',
  ],
  dependencies: deps,
)
compoui = declare_dependency(
  # sources: lib_compoui,
  link_with: lib_compoui,          # makes it a static lib dependency
  dependencies: deps,
  include_directories: [include_directories('..')],   # expose ../compoui
)