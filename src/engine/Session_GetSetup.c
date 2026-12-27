/* Returns the session setup block (gSessionSetup: state, player slot count, key, member mask),
 * stored by Session_StoreSetup. */

extern int gSessionSetup[4];

void *Session_GetSetup(void) {
    return gSessionSetup;
}
