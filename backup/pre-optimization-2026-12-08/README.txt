OpenMoHAA Vita — respaldo previo a optimizaciones (2026-12-08)

Este directorio conserva copias exactas de los tres archivos originales de la rama vita-port antes del perfil de optimización de prueba.

Restauración manual en la rama vita-port:
- Copiar backup/pre-optimization-2026-12-08/autoexec.cfg sobre misc/vita/main/autoexec.cfg
- Copiar backup/pre-optimization-2026-12-08/tr_vita_skin.c sobre code/renderergl1/tr_vita_skin.c
- Copiar backup/pre-optimization-2026-12-08/tr_vita_vbo.c sobre code/renderergl1/tr_vita_vbo.c

No se han sustituido todavía los archivos C del renderer por los de upstream; por ahora solo se cambió el perfil de arranque para habilitar r_vita_force_mtex, r_vita_vbo_world y r_vita_gpu_skinning. Esto requiere prueba real en PS Vita y no garantiza por sí solo resolver la caída de FPS.
