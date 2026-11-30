extern void putInMemory(int segment, int address, char character);
extern int interrupt(int number, int ax, int bx, int cx, int dx);
extern void makeInterrupt21(void);
extern void launchProgram(int segment);

void printString(char* text);
void readString(char* buffer);
void readSector(char* buffer, int sector);
void readFile(char* name, char* buffer, int* sectorsRead);
void executeProgram(char* name);
void terminate(void);
void handleInterrupt21(int ax, int bx, int cx, int dx);

int main(void)
{
        makeInterrupt21();
        executeProgram("shell");
        while (1)
                ;
        return 0;
}

void printString(char* text)
{
        int i;

        for (i = 0; text[i] != '\0'; i++)
                interrupt(0x10, 0x0e00 | (unsigned char)text[i], 0, 0, 0);
}

void readString(char* buffer)
{
        int i;
        int key;
        char character;

        i = 0;
        while (1) {
                key = interrupt(0x16, 0, 0, 0, 0);
                character = (char)(key & 0x00ff);
                if (character == 0x0d) {
                        buffer[i] = '\0';
                        interrupt(0x10, 0x0e0d, 0, 0, 0);
                        interrupt(0x10, 0x0e0a, 0, 0, 0);
                        return;
                }
                if (character == 0x08) {
                        if (i > 0) {
                                i--;
                                interrupt(0x10, 0x0e08, 0, 0, 0);
                                interrupt(0x10, 0x0e20, 0, 0, 0);
                                interrupt(0x10, 0x0e08, 0, 0, 0);
                        }
                } else if (character >= 32 && character <= 126 && i < 79) {
                        buffer[i++] = character;
                        interrupt(0x10, 0x0e00 | (unsigned char)character,
                                  0, 0, 0);
                }
        }
}

void readSector(char* buffer, int sector)
{
        int relativeSector;
        int head;
        int track;
        int remainder;
        int cx;
        int dx;

        track = 0;
        remainder = sector;
        while (remainder >= 36) {
                remainder -= 36;
                track++;
        }
        if (remainder >= 18) {
                remainder -= 18;
                head = 1;
        } else {
                head = 0;
        }
        relativeSector = remainder + 1;
        cx = (track << 8) | relativeSector;
        dx = (head << 8) | 0x0080;
        interrupt(0x13, 0x0201, (int)buffer, cx, dx);
}

void readFile(char* name, char* buffer, int* sectorsRead)
{
        char directory[512];
        int entry;
        int character;
        int sectorIndex;
        int sector;
        int offset;
        int matches;
        int nameEnded;
        int nameCharacter;

        *sectorsRead = 0;
        readSector(directory, 2);

        for (entry = 0; entry < 512; entry += 32) {
                if (directory[entry] == '\0')
                        continue;
                matches = 1;
                nameEnded = 0;
                for (character = 0; character < 6; character++) {
                        nameCharacter = 0;
                        if (!nameEnded) {
                                nameCharacter = (unsigned char)name[character];
                                if (nameCharacter == 0)
                                        nameEnded = 1;
                        }
                        if (nameCharacter !=
                            (unsigned char)directory[entry + character]) {
                                matches = 0;
                                break;
                        }
                }
                if (matches)
                        break;
        }
        if (entry == 512)
                return;

        for (sectorIndex = 0; sectorIndex < 26; sectorIndex++) {
                sector = (unsigned char)directory[entry + 6 + sectorIndex];
                if (sector == 0)
                        break;
                offset = sectorIndex * 512;
                readSector(buffer + offset, sector);
                (*sectorsRead)++;
        }
}

void executeProgram(char* name)
{
        char buffer[13312];
        int sectorsRead;
        int i;
        int address;

        readFile(name, buffer, &sectorsRead);
        if (sectorsRead == 0)
                return;

        for (i = 0; i < sectorsRead * 512; i++) {
                address = i;
                putInMemory(0x2000, address, buffer[i]);
        }
        launchProgram(0x2000);
}

void terminate(void)
{
        char shellName[6];

        shellName[0] = 's';
        shellName[1] = 'h';
        shellName[2] = 'e';
        shellName[3] = 'l';
        shellName[4] = 'l';
        shellName[5] = '\0';
        executeProgram(shellName);
        while (1)
                ;
}

void handleInterrupt21(int ax, int bx, int cx, int dx)
{
        switch (ax) {
        case 0:
                printString((char*)bx);
                break;
        case 1:
                readString((char*)bx);
                break;
        case 2:
                readSector((char*)bx, cx);
                break;
        case 3:
                readFile((char*)bx, (char*)cx, (int*)dx);
                break;
        case 4:
                executeProgram((char*)bx);
                break;
        case 5:
                terminate();
                break;
        }
}
