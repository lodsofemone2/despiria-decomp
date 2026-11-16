int f(void)
{
    G4 = G3;
    switch (S) {
    case 0:
        G0++;
        break;
    case 1:
        if (F[0] & 32) {
            G1 = 0;
            G2 = 100;
        }
        break;
    }
    return 0;
}
