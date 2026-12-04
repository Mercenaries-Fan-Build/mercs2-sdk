/* m2_physics.h — the game's Havok sites a fix detours, found in the running image.
 *
 * m2-sdk.dll resolves them by byte signature and checks each against the others
 * (mercs2_formats::group_filter_sites), so a fix built on them arms on every build the signatures match
 * rather than on one exe's addresses:
 *
 *     m2_group_filter_sites g;
 *     g.size = sizeof g;
 *     if (!m2_physics_group_filter_sites(&g)) m2_logf("group filter: %s", m2_physics_last_error());
 *
 * The call waits up to 30 s for SecuROM to decrypt the game's code. Never call it from DllMain.
 */
#ifndef M2_PHYSICS_H
#define M2_PHYSICS_H

#include "m2_api.h"

/* The hkpGroupFilter constructor (class names are RTTI claims). Every ray cast builds one on the stack and
 * calls `ctor`, a `.text` thunk, with ESI = the object; it returns EAX = the object. In a v1.0-code build its
 * body calls the base constructor and stores the first vtable natively, then runs the rest of its stores in
 * the SecuROM interpreter; in a v1.1-code build the whole body is native. Since 0.6.5. */
typedef struct m2_group_filter_sites {
    unsigned int size;      /* set by the caller: sizeof(m2_group_filter_sites) */
    unsigned int interpreted; /* 1: the body runs in the interpreter (v1.0 code); 0: native (v1.1), and
                             * ctor and slot are NULL */
    void* ctor;             /* the thunk the callers call (`jmp [slot]`): the hook target */
    void** slot;            /* the thunk's slot, which holds body */
    void* body;             /* the constructor's body */
    void* base_ctor;        /* hkpCollisionFilter's constructor: thiscall (ECX = the object), returns EAX,
                             * writes the object only */
    void* vtables[5];       /* the vtables the constructor stores at +0x00, +0x08, +0x0C, +0x10, +0x14 */
} m2_group_filter_sites;

/* Fill *out (out->size set by the caller). 1 on success; 0 with m2_physics_last_error() set and *out
 * untouched: a NULL out, a size smaller than this header's struct, or sites that did not resolve within
 * 30 s (the message names what did not match). Since 0.6.5. */
M2_API int m2_physics_group_filter_sites(m2_group_filter_sites* out);

/* The constructor v1.1 has, on any build: the base constructor on `object`, then the five vtables,
 * +0x20 = 2, -1 into every dword +0x34..+0xB0, and +0x30 = 0. Writes nothing past +0xB3. Returns `object`;
 * NULL with m2_physics_last_error() set when `object` is NULL or the sites have not resolved (call
 * m2_physics_group_filter_sites first). Since 0.6.5. */
M2_API void* m2_physics_group_filter_construct(void* object);

/* The last failure a physics call recorded on the calling thread, or NULL. Valid until that thread's next
 * failure; another thread's failure never touches it. Also in m2-sdk.log. Since 0.6.5. */
M2_API const char* m2_physics_last_error(void);

#endif /* M2_PHYSICS_H */
