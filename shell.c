extern void syscall(int ax, int bx, int cx, int dx);

char fileBuffer[13313];

void print(char* text);
void parseLine(char* line, char* command, char* name);
int sameString(char* left, char* right);

int main(void)
{
        char line[80];
        char command[80];
        char name[80];
        int sectorsRead;

        while (1) {
                print("SHELL> ");
                syscall(1, (int)line, 0, 0);
                parseLine(line, command, name);

                if (sameString(command, "type")) {
                        if (name[0] == '\0') {
                                print("Usage: type filename\r\n");
                                continue;
                        }
                        syscall(3, (int)name, (int)fileBuffer,
                                (int)&sectorsRead);
                        if (sectorsRead == 0) {
                                print("File not found.\r\n");
                                continue;
                        }
                        fileBuffer[sectorsRead * 512] = '\0';
                        syscall(0, (int)fileBuffer, 0, 0);
                } else if (sameString(command, "exec")) {
                        if (name[0] == '\0') {
                                print("Usage: exec filename\r\n");
                                continue;
                        }
                        syscall(4, (int)name, 0, 0);
                        print("Program not found.\r\n");
                } else if (command[0] != '\0') {
                        print("Bad command.\r\n");
                }
        }
        return 0;
}

void print(char* text)
{
        syscall(0, (int)text, 0, 0);
}

int sameString(char* left, char* right)
{
        int i;

        for (i = 0; left[i] == right[i]; i++) {
                if (left[i] == '\0')
                        return 1;
        }
        return 0;
}

void parseLine(char* line, char* command, char* name)
{
        int i;
        int j;

        i = 0;
        while (line[i] == ' ' || line[i] == '\t')
                i++;
        j = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t') {
                command[j++] = line[i++];
        }
        command[j] = '\0';

        while (line[i] == ' ' || line[i] == '\t')
                i++;
        j = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t') {
                if (j < 79)
                        name[j++] = line[i];
                i++;
        }
        name[j] = '\0';
}
