/* pad: fragment at 0x8C065726 (sample-20). */

extern int B_8C555CFC;
extern int B_8C555CE0;

int sys_070752(void);
void sound_06fc00(void);
void lib_8c0d0594(void);

void pad_065726(int port, int code)
{
    if (code == -23 || code == -33) {
        B_8C555CFC |= 8;
        B_8C555CE0 = 1;
        if ((sys_070752() & 4) == 0) {
            sound_06fc00();
            lib_8c0d0594();
        }
    }
    return;
}
