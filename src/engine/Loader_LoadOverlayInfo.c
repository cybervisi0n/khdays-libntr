/* Waits for the card thread, then loads the overlay info. */

extern void FSi_WaitForCardThread(void *arg0);


int Loader_LoadOverlayInfo(void *info, int proc, int id) {
    FSi_WaitForCardThread(info);
    return FS_LoadOverlayInfo(info, proc, id);
}
