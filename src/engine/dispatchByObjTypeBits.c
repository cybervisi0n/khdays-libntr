/* Appends a tile's cell to the channel buffer, flagged when its kind is 1 or 4. */

extern int IsKind1Or4(int x);
extern void ChannelBuf_Append(const void *a, unsigned int b, int c, int d);
void dispatchByObjTypeBits(void *param_1, int param_2) {
    int t = IsKind1Or4((unsigned int)((unsigned int)*(unsigned short *)param_1 << 0x1a) >> 0x1b);
    ChannelBuf_Append(param_1, param_2, t, 0);
}
