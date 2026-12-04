# Builds the consumer smoke test the same way a real mod does — including the `include ../../sdk.mk`
# spelling, so if that contract breaks this breaks with it.

include ../../sdk.mk

CC_MINGW = i686-w64-mingw32-gcc
TARGET   = consumer.asi

.PHONY: all clean verify

all: $(TARGET)

$(TARGET): consumer.c $(M2_IMPLIB)
	$(CC_MINGW) -O2 -Wall -shared $(M2_CFLAGS) -o $@ consumer.c $(M2_LDFLAGS) -lkernel32 -luser32

# The import library only exists once the SDK is built; say so plainly rather than failing inside ld.
$(M2_IMPLIB):
	@echo "error: $(M2_IMPLIB) not found — run 'make build' at the SDK root first" >&2
	@exit 1

# ★ The assertion that matters. Compiling proves the headers agree; only the import table proves the
# mod will actually bind to the shared layer at load time rather than having inlined a private copy.
verify: $(TARGET)
	@i686-w64-mingw32-objdump -p $(TARGET) | grep -q "DLL Name: m2-sdk.dll" \
		|| { echo "FAIL: $(TARGET) does not import m2-sdk.dll" >&2; exit 1; }
	@i686-w64-mingw32-objdump -p $(TARGET) | grep -q "m2_loadtrigger_on_phase" \
		|| { echo "FAIL: $(TARGET) does not import m2_loadtrigger_on_phase" >&2; exit 1; }
	@for sym in m2_shader_add_pixel m2_shader_add_vertex m2_shader_outcome m2_shader_status_name m2_render_tree_sites m2_render_display_mode_sites m2_render_display_mode_filter m2_render_pick_display_mode m2_render_last_error m2_physics_group_filter_sites m2_physics_group_filter_construct m2_physics_last_error m2_lua_ref m2_lua_unref m2_lua_push_ref m2_lua_pcall m2_lua_pop; do \
		i686-w64-mingw32-objdump -p $(TARGET) | grep -q " $$sym$$" \
			|| { echo "FAIL: $(TARGET) does not import $$sym" >&2; exit 1; }; \
	done
	@echo "OK: $(TARGET) imports m2-sdk.dll"

clean:
	rm -f $(TARGET)
