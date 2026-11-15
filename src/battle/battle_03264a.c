/* battle: fragment at 0x8C03264A (sample-20). */

int battle_03264a(short kind)
{
    switch (kind) {
    case 1:
        return 2;
    case 2:
        return 3;
    case 4:
        return 0;
    case 5:
        return 1;
    default:
        return -1;
    }
}
