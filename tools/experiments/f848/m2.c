int f(void)
{
    G4 = G3;
    if (S == 0) {
        G0++;
    } else if (S == 1) {
        if (F[0] & 32) {
            G1 = 0;
            G2 = 100;
        }
    } else if (S == 2) {
        G3 = 0;
        return 1;
    }
    return 0;
}
