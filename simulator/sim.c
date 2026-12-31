#define _CRT_SECURE_NO_WARNINGS

/*
      The simulator code
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <stdint.h>
#define mem_size 4096
#define line_length 9
#define HALT 21
#define DISK_SIZE 16384
bool leds_change = false;
bool display_7_seg = false;
bool irq_handling = false;

int registers[16] = { 0 };   // regs values array
int hw_reg[23] = { 0 };      // hw regs values aee
char* hw_names[23] = {       // hw regs names
    "irq0enable", "irq1enable", "irq2enable", "irq0status", "irq1status", "irq2status",
    "irqhandler", "irqreturn", "clcs", "leds", "display7seg", "timerenable", "timercurrent",
    "timermax", "diskcmd", "disksector", "diskbuffer", "diskstatus", "reserved", "reserved",
    "monitoraddr", "monitordata", "monitorcmd"
};

memcopy(FILE* memin, char mem[][line_length]) {      // copy the mem into arry to be esy to use
    char mem_line[10];
    int line = 0;

    while (fgets(mem_line, 10, memin) != NULL) {      // get lines one by one
        mem_line[8] = '\0';
        strcpy(mem[line], mem_line);                 // copy line into the arr
        line++;
    }

    int temp = line;
    while (temp < mem_size) {                        //
        strcpy(mem[temp], "00000000");               // fill the rist of the array with zeros
        temp++;                                      //
    }                                                //
    return;
}

int decode(char mem[][line_length], int pc, int* opcode, int* rd, int* rs, int* rt, bool* bigimm) {
    char line[9] = "", chropcode[3] = "", chrrd[2] = "", chrrs[2] = "", chrrt[2] = "";    // func to decode lines
    strcpy(line, mem[pc]);                                                                // get the line 
    for (int i = 0; i < 2; i++) {
        chropcode[i] = line[i];                                                           // get the opcode in char
    }
    chropcode[2] = '\0';
    chrrd[0] = line[2];                                                                   // get rd
    chrrs[0] = line[3];                                                                   // get rs
    chrrt[0] = line[4];                                                                   // get rt
    *opcode = (int)strtol(chropcode, NULL, 16);                                           // opcod char -> int
    *rd = (int)strtol(chrrd, NULL, 16);                                                   // rd char -> int
    *rs = (int)strtol(chrrs, NULL, 16);                                                   // rs char -> int
    *rt = (int)strtol(chrrt, NULL, 16);                                                   // tr char -> int
    char temp = line[5];
    char temp_str[2] = { temp,'\0' };
    *bigimm = ((int)strtol(temp_str, NULL, 16) == 1);                                     // get bigimm
    int imm;
    if (*bigimm) {                                                                        // if pigimm:
        char temp[9];                                                                     // 
        strcpy(temp, mem[pc + 1]);                                                        // get the imm
        imm = (int32_t)strtol(temp, NULL, 16);                                            // from the next line
        hw_reg[8]++;                                                                      // clk++ for the another line 
    }
    else {                                                                                // if not
        char chrimm[3] = "";                                                              // 
        chrimm[0] = line[6];                                                              // get the imm
        chrimm[1] = line[7];                                                              // from the same
        chrimm[2] = '\0';                                                                 // line
        imm = (int8_t)strtol(chrimm, NULL, 16);
    }
    return imm;
}

void fillTrace(FILE* trace, char line[], int pc) {                                        // func to fill the trace
    fprintf(trace, "%08X %03X %s ", hw_reg[8], pc, line);                                 // print the cycle, the pc, the opcode
    for (int i = 0; i < 16; i++) {                                                        // print the value 
        fprintf(trace, "%08X", (unsigned int)registers[i]);                               // of all regs
        if (i != 15) {                                                                    // if not the last one
            fprintf(trace, " ");                                                          // dont print ' ' 
        }
    }
    fprintf(trace, "\n");
    return;
}

int* getIrqs2(char* irq2inF, int* irq_num) {                                              // func to get the irqs 2 from the gile
    FILE* irq2in = fopen(irq2inF, "r");                                                   // open the file
    if (!irq2in) {
        perror("Failed to open file");                                                    // check if open                   
        *irq_num = 0;                                                                     //
        exit(0);                                                                          //
    }

    int* irqs2 = NULL;
    int count = 0;
    int capacity = 10;
    irqs2 = malloc(capacity * sizeof(int));                                               // allocate mem to irqs
    if (!irqs2) {                                                                         //
        perror("Memory allocation failed");                                               // check if allocation sucsseded
        fclose(irq2in);                                                                   //
        *irq_num = 0;
        return NULL;
    }
    int num;
    while (fscanf(irq2in, "%d", &num) == 1) {                                             //  get irqs from the file
        if (count == capacity) {
            capacity += 10;
            int* temp = realloc(irqs2, capacity * sizeof(int));                           // if we run out of allocated memory, reallocate
            if (!temp) {                                                                  //
                perror("Reallocation failed");                                            // check if reallocate sucsseeded
                free(irqs2);                                                              //
                fclose(irq2in);                                                           //
                *irq_num = 0;                                                             //
                return NULL;                                                              //
            }                                                                             //
            irqs2 = temp;
        }
        irqs2[count++] = num;
    }
    fclose(irq2in);                                                                       // clos irq2 file
    *irq_num = count;                                                                     // get how many irqs we have
    return irqs2;
}

int isIrq2(int* irqs2, int cycle, int irq2_num, bool bigimm) {                            // check if we ar on irq cycke:
    for (int i = 0; i < irq2_num; i++) {                                                  // run on irqs
        if ((irqs2[i] == cycle) || (bigimm && (irqs2[i] == cycle - 1))) {                 // if we in the same sycle
            return 1;                                                                     // return 1
        }
    }
    return 0;                                                                             // else return o 
}
// func to make a disk array:
void makeDisk(char* diskinF, char disk[128][128][9]) {                                   // open the disk file
    FILE* diskin = fopen(diskinF, "r");
    if (!diskin) {                                                                       // check
        perror("Failed to open file");
        exit(0);
    }
    int sector = 0, line = 0;
    char lines[9];
    while (fscanf(diskin, "%s", lines) == 1) {                                           // scan all the lines 
        strcpy(disk[sector][line], lines);                                               // and put them in the arr
        line++;
        if (line == 128) {                                                               // and saperate them to sectors
            line = 0;
            sector++;
        }
        if (sector == 128) {
            break;
        }
    }
    for (sector; sector < 128; sector++) {                                               // fill the rest of lines 
        for (line; line < 128; line++) {                                                 // in the disk withe zeros
            strcpy(disk[sector][line], "00000000");
        }
    }
    return;
}

void readWriteDisk(char mem[][line_length], char disk[128][128][9], int hw_reg[23]) {    // func to read/ write to disk
    if (hw_reg[14] == 1) {                                                               // if read:
        for (int i = 0; i < 128; i++) {
            strcpy(mem[hw_reg[16] + i], disk[hw_reg[15]][i]);                            // copy the sector from disck to mem
        }
    }
    else if (hw_reg[14] == 2) {                                                          // if write:
        for (int i = 0; i < 128; i++) {
            strcpy(disk[hw_reg[15]][i], mem[hw_reg[16] + i]);                            // copy the asector to the desck
        }
    }
    return;
}

void sitPexil(int* monitor, int address, int data) {
    ((int*)monitor)[address] = data;                                                   // set pexil on given address
    return;
}

void fillHwRegTrace(FILE* hw_trace_file, int opcode, int rd, int rs, int rt) {        // func to print in hw_trac file
    if (opcode == 19) {
        fprintf(hw_trace_file, "%08X READ %s %08X\n", hw_reg[8], hw_names[registers[rs] + registers[rt]], hw_reg[registers[rs] + registers[rt]]);
    }
    else if (opcode == 20) {
        fprintf(hw_trace_file, "%08X WRITE %s %08X\n", hw_reg[8], hw_names[registers[rs] + registers[rt]], registers[rd]);
    }
    return;
}
/*
______________________________________________________________

            THE OPCODES FUNCTIONS:
______________________________________________________________
*/

int add(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    registers[rd] = registers[rs] + registers[rt];
    if (bigimm) {
        pc += 2;
        return pc;
    }
    pc += 1;
    return pc;
}

int sub(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    registers[rd] = registers[rs] - registers[rt];
    if (bigimm) {
        pc += 2;
        return pc;
    }
    pc += 1;
    return pc;
}

int mul(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    registers[rd] = registers[rs] * registers[rt];
    if (bigimm) {
        pc += 2;
        hw_reg[8]++;
        return pc;
    }
    pc += 1;
    return pc;
}

int and (int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    registers[rd] = registers[rs] & registers[rt];
    if (bigimm) {
        pc += 2;
        return pc;
    }
    pc += 1;
    return pc;
}

int or (int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    registers[rd] = registers[rs] | registers[rt];
    if (bigimm) {
        pc += 2;
        return pc;
    }
    pc += 1;
    return pc;
}

int xor (int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    registers[rd] = registers[rs] ^ registers[rt];
    if (bigimm) {
        pc += 2;
        return pc;
    }
    pc += 1;
    return pc;
}

int sll(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    registers[rd] = registers[rs] << registers[rt];
    if (bigimm) {
        pc += 2;
        return pc;
    }
    pc += 1;
    return pc;
}

int sra(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    registers[rd] = registers[rs] >> registers[rt];
    if (bigimm) {
        pc += 2;
        return pc;
    }
    pc += 1;
    return pc;
}

int srl(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    registers[rd] = (unsigned)registers[rs] >> registers[rt];
    if (bigimm) {
        pc += 2;
        return pc;
    }
    pc += 1;
    return pc;
}

int beq(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    if (registers[rs] == registers[rt]) {
        pc = registers[rd];
        return pc;
    }
    if (bigimm) {
        pc += 2;
        return pc;
    }
    pc++;
    return pc;
}

int bne(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    if (registers[rs] != registers[rt]) {
        pc = registers[rd];
        return pc;
    }
    if (bigimm) {
        pc += 2;
        return pc;
    }
    pc++;
    return pc;
}

int blt(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    if (registers[rs] < registers[rt]) {
        pc = registers[rd];
        return pc;
    }
    if (bigimm) {
        pc += 2;
        return pc;
    }
    pc++;
    return pc;
}

int bgt(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    if (registers[rs] > registers[rt]) {
        pc = registers[rd];
        return pc;
    }
    if (bigimm) {
        pc += 2;
        return pc;
    }
    pc++;
    return pc;
}

int ble(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    if (registers[rs] <= registers[rt]) {
        pc = registers[rd];
        return pc;
    }
    if (bigimm) {
        pc += 2;
        return pc;
    }
    pc++;
    return pc;
}

int bge(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    if (registers[rs] >= registers[rt]) {
        pc = registers[rd];
        return pc;
    }
    if (bigimm) {
        pc += 2;
        return pc;
    }
    pc++;
    return pc;
}

int jal(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    if (bigimm) {
        registers[rd] = pc + 2;
    }
    else registers[rd] = pc + 1;
    pc = registers[rs];

    return pc;
}

int lw(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {

    registers[rd] = (int)strtol(mem[abs(registers[rs] + registers[rt])], NULL, 16);
    if (bigimm) {
        pc += 2;
        return pc;
    }
    return pc + 1;
}

int sw(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    sprintf(mem[abs(registers[rs] + registers[rt])], "%08X", registers[rd]);
    if (bigimm) {
        pc += 2;
        return pc;
    }
    return pc + 1;
}

int reti(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    irq_handling = false;
    return hw_reg[7];
}

int in(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    registers[rd] = hw_reg[registers[rs] + registers[rt]];
    if (bigimm) {
        pc += 2;
        return pc;
    }
    return pc + 1;
}

int out(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    hw_reg[registers[rs] + registers[rt]] = registers[rd];
    if (registers[rs] + registers[rt] == 9) {
        leds_change = true;
    }
    if (registers[rs] + registers[rt] == 10) {
        display_7_seg = true;
    }
    if (bigimm) {
        pc += 2;
        hw_reg[8]++;
        return pc;
    }
    return pc + 1;
}

int halt(int rd, int rs, int rt, int pc, char mem[][line_length], bool bigimm) {
    return pc;
}
/*
____________________________________________________

        END OF OPCODE FUNCTIONS.
____________________________________________________
*/


char* intToBinary8(int n) {                           // func that convert decimal tp bunary
    static char output[9];
    for (int i = 7; i >= 0; i--) {
        output[7 - i] = ((n >> i) & 1) + '0';
    }
    output[8] = '\0';
    return output;
}

void printCycles(char* sycles_file) {                // print on cycles file:
    FILE* sycles = fopen(sycles_file, "w");          // open file 
    if (!sycles) {
        perror("Failed to open file");               // check if open
        exit(0);
    }                                                // print cycles in file
    fprintf(sycles, "%08X", hw_reg[8]);              // close file 
    fclose(sycles);
    return;
}

void printDisk(char* diskout_file, char disk[128][128][9]) {  // func to print on disckout file: 
    FILE* diskout = fopen(diskout_file, "w");                 // open file
    if (!diskout) {
        perror("Failed to open file");                        // check if open
        exit(0);
    }
    for (int i = 0; i < 128; i++) {
        for (int j = 0; j < 128; j++) {
            fprintf(diskout, "%s\n", disk[i][j]);             // print all the sectors
        }
    }
    fclose(diskout);                                          // close file
}

void printMonitor(char* monitor_file, char* monitorYuv_file, int monitor[256][256]) {     // print in monitor files
    FILE* monitorF = fopen(monitor_file, "w");                                            // open file 1
    if (!monitorF) {                                                                      //
        perror("Failed to open file");                                                    // check if open
        exit(0);                                                                          //
    }                                                                                     //
    FILE* monitorYuv = fopen(monitorYuv_file, "w");                                       // open file 2
    if (!monitorYuv) {                                                                    //
        perror("Failed to open file");                                                    // check if open
        exit(0);                                                                          //
    }                                                                                     //
    for (int i = 0; i < 256; i++) {                                                       //
        for (int j = 0; j < 256; j++) {                                                   //
            fprintf(monitorF, "%02X\n", monitor[i][j]);                                   // print to file 1 the rellevant value
            fprintf(monitorYuv, "%s\n", intToBinary8(monitor[i][j]));                     // print to file 2 the rellevant value
        }                                                                                 //
    }                                                                                     // close file 1
    fclose(monitorF);                                                                     // close file 2
    fclose(monitorYuv);
}

void updateLeds(FILE* leds_File) {                                                       // update leds file:
    if (leds_change) {                                                                   // whenever leds change
        fprintf(leds_File, "%08X %08X\n", hw_reg[8], hw_reg[9]);                         // print leds into file
        leds_change = false;                                                             // turn of leds_change
    }
}

void updateDisplay7seg(FILE* display7seg) {                                              // update Display7seg file:
    if (display_7_seg) {                                                                 // whenever Display7seg change
        fprintf(display7seg, "%08X %08X\n", hw_reg[8], hw_reg[10]);                      // print Display7seg into file
        display_7_seg = false;                                                           // turn of Display7seg
    }
    return;
}

void fillRegout(char* regout_file) {                                                     // fill regout file:
    FILE* regout = fopen(regout_file, "w");                                              // open file
    if (!regout) {                                                                       //
        perror("Failed to open file");                                                   // check if open
        exit(0);                                                                         //
    }                                                                                    //
    for (int i = 2; i < 16; i++) {                                                       // print regs 
        fprintf(regout, "%08X\n", registers[i]);                                         //
    }                                                                                    // close file
    fclose(regout);                                                                      //
    return;
}

void printMem(char* memout_file, char mem[mem_size][line_length]) {                      // print the out mem
    FILE* memout = fopen(memout_file, "w");                                              // open file
    if (!memout) {                                                                       //
        perror("Failed to open file");                                                   // check if open
        exit(0);                                                                         //
    }                                                                                    //
    for (int i = 0; i < mem_size; i++) {                                                 // print the mem intoit
        fprintf(memout, "%s\n", mem[i]);                                                 //
    }                                                                                    //
    fclose(memout);                                                                      // close file
    return;                                                                              //
}                                                                                        //


// main func
int main(int argc, char* argv[]) {
    int (*operations[22])(int, int, int, int, char*, bool) = {  // vector with pointers to the operations functions
        add, sub, mul, and, or , xor, sll, sra, srl, beq, bne,
        blt, bgt, ble, bge, jal, lw, sw, reti, in, out, halt
    };
    int monitor[256][256] = { 0 };// monitor arr
    int irq2_num = 0, turn_of_diskstatus = 0, pc = 0;
    int rd, rs, rt, opcode = 0;
    bool bigimm = false;
    char mem[mem_size][line_length];
    FILE* memin = fopen(argv[1], "r");                   // open memin file
    if (!memin) {                                        //
        printf("eror file");                             // check if open
        exit(0);                                         //
    }                                                    //
    FILE* trace = fopen(argv[6], "w");                   // open trace file
    if (!trace) {                                        //
        printf("eror file");                             // check if open
        exit(0);                                         //
    }                                                    //
    FILE* hW_trace = fopen(argv[7], "w");                // open hw_trace file
    if (!hW_trace) {                                     //
        printf("eror file");                             // check if open
        exit(0);                                         //
    }                                                    //
    FILE* leds_file = fopen(argv[9], "w");               // open leds file
    if (!leds_file) {                                    //
        perror("Failed to open file");                   // check if open
        exit(0);                                         //
    }                                                    // 
    FILE* display7seg = fopen(argv[10], "w");            // open dis7seg file
    if (!display7seg) {                                  //
        perror("Failed to open file");                   // check if open
        exit(0);
    }
    int* irqs2 = getIrqs2(argv[3], &irq2_num);           // get irqs2
    memcopy(memin, mem);                                 // copy the mem
    char disk[128][128][9];                              // 
    makeDisk(argv[2], disk);                             // make&copy the disck
    char line[9];
    while (opcode != HALT) {                             // the main loop
        if ((hw_reg[3] && hw_reg[0] || hw_reg[4] && hw_reg[1] || hw_reg[5] && hw_reg[2]) && !irq_handling) {  // check irqs and hndle it
            irq_handling = true;
            hw_reg[7] = pc;
            pc = hw_reg[6];
        }
        if (hw_reg[14]) {                                     // check read/write to disk
            if (!hw_reg[17]) {                                // if already ysing the disk dont do
                hw_reg[17] = 1;                               //
                readWriteDisk(mem, disk, hw_reg);             //
                turn_of_diskstatus = hw_reg[8] + 1023;        //
            }
            else if (hw_reg[17] && (hw_reg[8] >= turn_of_diskstatus)) { // after 1024 cycles end readng
                hw_reg[17] = 0;
                hw_reg[14] = 0;
                hw_reg[4] = 1;
            }
        }

        if (hw_reg[22]) {                                              // if pixel update
            sitPexil(monitor, hw_reg[20], hw_reg[21]);                 // sit pixel
            hw_reg[22] = 0;                                            //
        }

        strcpy(line, mem[pc]);                                           // get the line
        registers[1] = decode(mem, pc, &opcode, &rd, &rs, &rt, &bigimm); // decode it
        fillTrace(trace, line, pc);                                      // fill trace
        pc = operations[opcode](rd, rs, rt, pc, mem, bigimm);            // do opration and get next pc
        fillHwRegTrace(hW_trace, opcode, rd, rs, rt);                    //fill hw_trace
        updateLeds(leds_file);                                           // update leds
        updateDisplay7seg(display7seg);                                  // update dis7seg
        if (hw_reg[11]) {                                                //
            hw_reg[12]++;                                                //     handle the timer
            if (hw_reg[12] == hw_reg[13]) {                              //
                hw_reg[3] = 1;                                           //
                hw_reg[12] = 0;
            }
        }
        hw_reg[5] = isIrq2(irqs2, hw_reg[8], irq2_num, bigimm);
        hw_reg[8]++;                                                     // cycle++
    }
    fclose(trace);                                                      // close and free evrything
    fclose(hW_trace);                                                   // close and free evrything
    fclose(leds_file);                                                  // close and free evrything
    fclose(display7seg);                                                // close and free evrything
    printCycles(argv[8]);                                               // close and free evrything
    printDisk(argv[11], disk);                                          // close and free evrything
    printMem(argv[4], mem);                                             // close and free evrything
    printMonitor(argv[12], argv[13], monitor);                          // close and free evrything
    fillRegout(argv[5]);                                                // close and free evrything
    free(irqs2);                                                        // close and free evrything
    return 0;
}