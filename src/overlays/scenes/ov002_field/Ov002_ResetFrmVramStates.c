/* Resets the frame texture and palette VRAM managers. */




void Ov002_ResetFrmVramStates(int arg0) {
    NNS_GfdResetFrmTexVramState(arg0);
    NNS_GfdResetFrmPlttVramState();
}
