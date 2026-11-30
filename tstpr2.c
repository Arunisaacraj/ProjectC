extern void syscall(int ax, int bx, int cx, int dx);

int main(void)
{
        syscall(0, (int)"tstpr2 is working!\r\n", 0, 0);
        syscall(5, 0, 0, 0);
        while (1)
                ;
        return 0;
}
