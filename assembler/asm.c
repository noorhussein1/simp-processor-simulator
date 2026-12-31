#define _CRT_SECURE_NO_WARNINGS

/*
      The assembler code
*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define LABLE_MAX_SIZE 51
#define MAX_LINE 501

int mem_final_size = 0;

/*
    data structure to save the lables and the locations.
*/

typedef struct lableQueue {                                                   //    new structure for the lables that has three feilds:
    char name[LABLE_MAX_SIZE];                                                //   *the name of the lable.
    int position;                                                             //   *the position of the lable.
    struct lableQueue* next;                                                  //   *the location of the next lable node.
}lableQueue;

lableQueue* createLable(char* name, int position) {                           //    function to creat a linked list of lales.
    lableQueue* new_lable = (lableQueue*)malloc(sizeof(lableQueue));
    strcpy(new_lable->name, name);                                            //    filling the feelds of the new lable.
    new_lable->position = position;                                           //    "   
    new_lable->next = NULL;                                                   //    "
    return new_lable;
}

void addLable(lableQueue** head, char* name, int position) {                  //    function that add anew lable to the list.
    lableQueue* new_node = createLable(name, position);                       //    creating aneow node for the the new lable
    if (*head == NULL) {                                                      //    if there was no nodes befor 
        *head = new_node;                                                     //    it is the head 
        return;                                                               //    of the list.
    }
    new_node->next = *head;                                                   //    else, we add the new lable to 
    *head = new_node;                                                         //    the front of the list
    return;
}


lableQueue* findLable(lableQueue* head, char* lable_name) {                   //    function that search for lable name in the list.
    lableQueue* temp = head;
    while (temp != NULL) {                                                    //    runs on the lables in the list
        if (strcmp(temp->name, lable_name) == 0) {                            //    and check if the lable name is equal to
            return temp;                                                      //    the one we want.
        }
        temp = temp->next;                                                    //    if the name is not found we return NULL.
    }
    return temp;
}


void freeQueue(lableQueue* head) {                                            //    function that free the memory we allocated to the lablelist
    lableQueue* temp;
    while (head != NULL) {                                                    //    we run on all the nodes
        temp = head;                                                          //    one by one and free them
        head = head->next;                                                    //    using free().
        free(temp);
        return;
    }
}



/*
    Data structure to sve the asmmply lines.
*/
// data structure for lines that hep us 
typedef struct linesQueue {                                                   // to sapirate the opcodes
    char opcode[6];                                                           // char opcod
    char rd[11];                                                              // the rd
    char rs[6];                                                               // the rs
    char rt[6];                                                               //the rt
    char imm[LABLE_MAX_SIZE];                                                 // the immediate
    int address;                                                              // the address in the memory 
    bool is_imm_label;                                                        // 1 if ther is a lable in the imm(for branch only)
    struct linesQueue* next;                                                  //
}linesQueue;                                                                  //

linesQueue* createLine(char* opcode, char* rd, char* rs, char* rt, char* imm, int address) {
    linesQueue* new_line = (linesQueue*)malloc(sizeof(linesQueue));           // func that create a new node
    strcpy(new_line->opcode, opcode);                                         // and fill the fieldes
    strcpy(new_line->rd, rd);                                                 //       "
    strcpy(new_line->rs, rs);                                                 //        "
    strcpy(new_line->rt, rt);                                                 //        "
    strcpy(new_line->imm, imm);                                               //        "
    new_line->address = address;                                              //        "
    new_line->is_imm_label = false;                                           //        "
    new_line->next = NULL;                                                    // 
    return new_line;                                                          //

}

void addLine(linesQueue** head, char* opcode, char* rd, char* rs, char* rt, char* imm, int address) {
    linesQueue* new_node = createLine(opcode, rd, rs, rt, imm, address);      // func that add anew line to the linked list
    if (isalpha(imm[0])) {                                                    // by creating anew node
        new_node->is_imm_label = true;                                        //checking if imm start with leter so imm is lable
    }                                                                         //
    if (*head == NULL) {                                                      //
        *head = new_node;                                                     //    if its the first line so it is the head
        return;                                                               //
    }                                                                         //
    linesQueue* temp = *head;                                                 //    if not
    while (temp->next != NULL) {                                              //searching for the last line
        temp = temp->next;                                                    // an place the new line after
    }                                                                         //
    temp->next = new_node;                                                    //
    return;                                                                   //
}
//
void freeLines(linesQueue* head) {                                            // run on all the 
    linesQueue* temp;                                                         // nodes in the 
    while (head != NULL) {                                                    // line linked list
        temp = head;                                                          //
        head = head->next;                                                    //
        free(temp);                                                           // and free all of them
        return;                                                               // (to be used at the end)
    }                                                                         //
}                                                                             //

/*

       part2- itrations

*/

lableQueue* lableCollector(FILE* assembly) {
    // line- the current line being read, letter1 is the first char 
    char line[MAX_LINE], letter1;
    // will contain the name of the label once iteration is complete
    char label_line[LABLE_MAX_SIZE];
    // the dots are used to say "this is a label"
    char dots[] = ":";

    // k is the char index for label name read, j is the index in the label name string we are building
    int k, j;
    // alone- will determine if it's a label only line or a label + command line
    bool alone;
    // counter will be the line number in the new hexadecimal code. it will go up when a line that gets translated is found
    int counter = 0;
    // the label list's head
    lableQueue* head = NULL;
    // go all the way through the file read a command
    while (fgets(line, MAX_LINE, assembly) != NULL)
    {
        // reset alone
        alone = false;
        letter1 = line[0];
        k = 0;
        if (strstr(line, ".word") != NULL) {
            if (strstr(line, "#") != NULL) { // however, ".word" can be in a remark. so check for that as well, if so go to another line
                if ((strstr(line, ".word")) < (strstr(line, "#"))) {
                    continue;
                }
            }
            else {
                continue;
            }
        }

        if (strstr(line, dots) != NULL) //If dots are found, this is a label
        {
            if (strstr(line, "#") != NULL) // however, ":" can be in a remark. so check for that as well, if so go to another line
                if ((strstr(line, dots)) > (strstr(line, "#")))
                    continue;
            //Read the label name, first reset indexes
            j = 0;

            // two dots is where ends to skip
            while (line[k] != ':') {
                // don't read tabs and spaces
                if (line[k] != '\t')
                    if (line[k] != ' ')
                    {
                        // grab the read char and put it in name string
                        label_line[j] = line[k];
                        // increment name string index
                        j++;
                    }
                // increment reading index
                k++;
            }


            // label name is null terminated
            label_line[j] = '\0';
            k++; // Check if the line is label line only by seeing if there are only spaces and tabs till the end
            while ((line[k] == ' ') || (line[k] == '\t')) {
                k++;
            }
            // only is 1 on label only line, otherwise 0
            if ((line[k] == '\n') || (line[k] == '#'))
                alone = true;
            // finally we add the label to label list
            addLable(&head, label_line, counter);
            if (alone) { // Only label line - add label and decrement counter
                counter = counter - 1;
            }
            counter++;
            continue;
        }
        while (line[k] == '\t' || line[k] == ' ') {
            k++;
        }
        if (line[k] == '\n' || line[k] == '#') {
            continue;
        }
        // increment hexa file line counter
        counter++;
    }
    // return the list
    return head;
}


// Function to parse the instruction fields (option, rd, rs, rt, imm)
int parse_fields(char* line, linesQueue** head, int line_num) {

    int j = 0, k = 0;
    char opcode[6], rd[11], rs[6], rt[6], imm[LABLE_MAX_SIZE];
    // Read opcode
    if (strstr(line, ":") != NULL) { // Line contains a label
        bool has_remark = strstr(line, "#") != NULL; //chick if the : after the #
        bool label_before_comment = has_remark && (strstr(line, ":") < strstr(line, "#"));
        bool has_label = !has_remark || label_before_comment;

        if (has_label)
        {
            while (line[k] != ':') {
                k++; // Skip to after label
            }
            k++;
            while (line[k] == ' ' || line[k] == '\t') { // get to the fitst letter
                k++;
            }
        }
    }
    while (line[k] == ' ' || line[k] == '\t') {// get to the fitst letter
        k++;
    }
    if (line[k] == '\n' || line[k] == '#') { // empty line
        return -1;                           // we ruturn -1 to sub ut from the addresses because it dosnt count
    }

    while (line[k] != ' ' && line[k] != '\t' && line[k] != '\n') {  // read the opcode
        opcode[j++] = line[k++];
    }
    opcode[j] = '\0';
    k++;
    while (line[k] == ' ' || line[k] == '\t') {  // skip taps and ' '
        k++;
    }

    if (strcmp(opcode, ".word") == 0) {                                               // if the opcode is .word
        j = 0;                                                                        //
        char address[11];                                                             // read the address
        while (line[k] != ' ') {                                                      //        "
            address[j++] = line[k++];                                                 //        "
        }                                                                             //    
        address[j] = '\0';                                                            //
        k++;                                                                          // fill tje fields wit 
        strcpy(rd, "00000");                                                          // zeros we dont need them
        strcpy(rs, "00000");                                                          //
        strcpy(rt, "00000");                                                          //
        j = 0;                                                                        //
        while (line[k] != ' ' && line[k] != '\n' && line[k] != '\t') {                //
            imm[j++] = line[k++];                                                     //
        }                                                                             //
        imm[j] = '\0';                                                                //
        int position;                                                                 //
        if (strstr(address, "0x") != NULL || strstr(address, "0X") != NULL) {         // read the address
            position = (int)strtol(address, NULL, 0);                                 //
        }                                                                             //
        else {                                                                        //
            position = atoi(address);                                                 //
        }                                                                             //
        addLine(head, opcode, rd, rs, rt, imm, position);                             //
        return -1;                                                                    // .word line dosnt count
    }                                                                                 //

    // Read rd
    j = 0;
    while (line[k] != ',') {
        rd[j++] = line[k++];
    }
    rd[j] = '\0';
    k += 1;
    while (line[k] == ' ') {
        k++;
    }

    // Read rs
    j = 0;
    while (line[k] != ',') {
        rs[j++] = line[k++];
    }
    rs[j] = '\0';
    k += 1;
    while (line[k] == ' ' || line[k] == '\t') {
        k++;
    }

    // Read rt
    j = 0;
    while (line[k] != ',') {
        rt[j++] = line[k++];
    }
    rt[j] = '\0';
    k += 1;
    while (line[k] == ' ' || line[k] == '\t') {
        k++;
    }

    // Read immediate
    j = 0;
    while (line[k] != ' ' && line[k] != '\t' && line[k] != '#' && line[k] != '\n') {
        imm[j++] = line[k++];
    }
    imm[j] = '\0';
    addLine(head, opcode, rd, rs, rt, imm, line_num);
    return 0;
}
//  funk that go on the input file
linesQueue* linesCollector(linesQueue* head, FILE* assembly) {                  // 
    char line[MAX_LINE];                                                        //  and extract the lines
    int line_num = 0;                                                           // 
    while (fgets(line, MAX_LINE, assembly) != NULL) {                           //  and send them to be added to the linked list
        int is_blank = parse_fields(line, &head, line_num);                     // 
        line_num += 1 + is_blank;                                               // 
    }                                                                           // 
    return head;
}

void fixPositions(lableQueue** lable_head, linesQueue** line_head) {                     // func that fix the address to 
    int add_position = 0;                                                                // be correct ass the address in the memo
    int int_imm;
    linesQueue* temp = *line_head;                                                       // 
    while (temp != NULL) {                                                               // 
        if (strcmp(temp->opcode, ".word") == 0) {                                        //if .word
            temp = temp->next;                                                           // dont tuch the address
            continue;                                                                    //
        }
        temp->address += add_position;                                                  // add the address of the line accordig to how mant bigimm we have
        if ((!(temp->is_imm_label) && ((int)strtol(temp->imm, NULL, 0) < -128 ||        // if bigimm ==1 
            (int)strtol(temp->imm, NULL, 0) > 127)) || temp->is_imm_label) {            //  
            add_position++;                                                             //
            lableQueue* templ = *lable_head;                                            //  add the psitions of the lables after this line 
            while (templ != NULL && templ->position > temp->address) {                  //  and the lines(on the next ittration)
                templ->position++;                                                      //
                templ = templ->next;                                                    //
            }                                                                           //
        }                                                                               //
        temp = temp->next;
    }
}

void replaceLabels(linesQueue** lines_head, lableQueue* labels_head) {                  // func that reblace the labels on the 
    linesQueue* templine = *lines_head;                                                 // imm field weth the real address
    int fix_positions = 0;                                                              //
    while (templine != NULL) {                                                          //  run on all the lines
        char ch[51];                                                                    //
        strcpy(ch, templine->imm);                                                      //  
        if (isalpha(ch[0])) {                                                           // if imm is lable
            int pos = findLable(labels_head, templine->imm)->position;                  // finde the same lable in the lbles linked list 
            sprintf(templine->imm, "%d", pos);                                          // and reblace it
        }                                                                               //
        templine = templine->next;                                                      //  go to the next line
    }                                                                                   //
    return;
}

void fillMem(linesQueue* head, char mem[4096][9]) {              // func that fill the mem arry with the final content
    char* opcodes[2][22] = {                                     //array with the obcodes names and code
     {"add","sub","mul","and","or","xor","sll","sra","srl","beq","bne","blt","bgt","ble","bge","jal","lw","sw","reti","in","out","halt"},
     {"00", "01", "02", "03", "04", "05", "06", "07", "08", "09", "0A", "0B", "0C", "0D", "0E", "0F","10","11","12", "13", "14", "15" }
    };
    char* registers[2][16] = {                                   // registers names and number
        {"$zero","$imm","$v0","$a0","$a1","$a2","$a3","$t0","$t1","$t2","$s0","$s1","$s2","$gp","$sp","$ra"},
        {"0","1","2","3","4","5","6","7","8","9","A","B","C","D","E","F"}
    };
    linesQueue* temp = head;
    while (temp != NULL) {                                                            // run on all lines
        if (strcmp(temp->opcode, ".word") == 0) {                                     // if .word
            sprintf(mem[temp->address], "%08X", (int)strtol(temp->imm, NULL, 0));     // copy the value on the right address
            if (temp->address > mem_final_size) {                                     // update the mem size
                mem_final_size = temp->address;                                       //
            }                                                                         //
        }                                                                             //
        else {                                                                        //  
            char memline[9], rd[2], rs[2], rt[2];                                     //
            char bigimm[2] = "0";                                                     //
            for (int i = 0; i < 22; i++) {                                            // copy the opcode code to the 
                if (strcmp(temp->opcode, opcodes[0][i]) == 0) {                       // line we about to put in mem
                    strcpy(memline, opcodes[1][i]);                                   //
                    break;                                                            //
                }                                                                     //
            }                                                                         //
                                                                                      //
            for (int i = 0; i < 16; i++) {                                            // copy the rigisters 
                if (strcmp(temp->rd, registers[0][i]) == 0) {                         // codes, 
                    strcpy(rd, registers[1][i]);                                      // ''
                }                                                                     // ''
                if (strcmp(temp->rs, registers[0][i]) == 0) {                         //   "
                    strcpy(rs, registers[1][i]);                                      //   "
                }                                                                     //   "
                if (strcmp(temp->rt, registers[0][i]) == 0) {                         //   "
                    strcpy(rt, registers[1][i]);                                      //   "
                }
            }
            if ((temp->is_imm_label != 1 && ((int)strtol(temp->imm, NULL, 0) < -128 ||  // check bigimm
                (int)strtol(temp->imm, NULL, 0) > 127)) || temp->is_imm_label) {        // check bigimm
                strcpy(bigimm, "1");                                                    // check bigimm
            }
            strcat(memline, rd);                                                        // copy the registers
            strcat(memline, rs);                                                        // to the line
            strcat(memline, rt);                                                        //
            strcat(memline, bigimm);
            if (strcmp(bigimm, "0") == 0) {                                             // if no bigimm
                char hex_str[3];                                                        // then we need one line
                sprintf(hex_str, "%02X", (unsigned char)strtol(temp->imm, NULL, 0));    // we copy the imm to its place
                strcat(memline, hex_str);                                               //
                strcpy(mem[temp->address], memline);                                    //  and put the line on the 
                if (temp->address > mem_final_size) {                                   //  correct addris in the mem arr
                    mem_final_size = temp->address;                                     //  update the mem size
                }                                                                       //
            }                                                                           //
            else {                                                                                     // if we need 2 lines 
                strcat(memline, "00");                                                                 // we fill the imm with 0
                strcpy(mem[temp->address], memline);                                                   // we put the line in its addres
                sprintf(mem[temp->address + 1], "%08X", (unsigned int)strtol(temp->imm, NULL, 0));     // and we put the imm in the next line
                if (temp->address + 1 > mem_final_size) {                                              //
                    mem_final_size = temp->address + 1;                                                    // update the size
                }                                                                                      //
            }                                                                                          //
        }                                                                                              //
        temp = temp->next;
    }
    return;
}                                                                                //
                                                                                 // initiate mem with zeros
void initMem(char mem[4096][9]) {                                                //
    for (int i = 0; i < 4096; i++) {                                             //
        strcpy(mem[i], "00000000");                                              //
    }                                                                            //
}

void fillMemFile(char mem[4096][9], FILE* out_file) {                            // copy the mem arr
    for (int i = 0; i <= mem_final_size; i++) {                                  // on the outout file
        fprintf(out_file, "%s\n", mem[i]);                                       //
    }                                                                            //
}

int main(int argc, char* argv[]) {
    char mem[4096][9];
    initMem(mem);                              // init mem
    lableQueue* headlabel = NULL;
    linesQueue* headline = NULL;
    FILE* asemb = fopen(argv[1], "r");         // open the asembly file
    if (asemb == NULL) {                       //
        perror("Failed to open output file");  // check if open
        exit(1);
    }
    headlabel = lableCollector(asemb);         // collect labels
    fclose(asemb);
    asemb = fopen(argv[1], "r");               // re open the assembly file to start from the top
    if (asemb == NULL) {
        perror("Failed to open output file");  // check if open
        exit(1);
    }
    headline = linesCollector(headline, asemb);// collect lines
    fixPositions(&headlabel, &headline);       // fix positions
    lableQueue* temp = headlabel;
    replaceLabels(&headline, headlabel);       // replace lables
    fillMem(headline, mem);                    // fill the mem array
    FILE* out_file = fopen(argv[2], "w");      // open the out file
    if (out_file == NULL) {
        perror("Failed to open output file");  // check if open
        exit(1);
    }
    fillMemFile(mem, out_file);                // print the mem arr into the file
    fclose(out_file);                          // fre and close evereything
    freeLines(headline);                       //           "
    freeQueue(headlabel);                      //           "
    fclose(asemb);                             //           "
    return 0;                                  //           "
}