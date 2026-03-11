// ============================================================
// MISCS — Mini Instruction Set CPU Simulator
// Author  : Karan Joy Kundu
// Roll    : 2409056 | Batch : 2024
// Program : B.Sc. in Electrical & Communication Engineering
// Year    : 1st Year, 2nd Semester
// KUET, Bangladesh | March 10, 2026
// ============================================================

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int A = 0; // Register A
int B = 0; // Register B
int C = 0; // Register C
int memory[100] = {0}; //RAM slots, accessible by index 0-99
int PC = 0; //Program Counter, tells which line to execute
int running = 1; //tells if the cpu is on or not, 1 on   &   0 off
int ZF = 0; // Zero Flag set by CMP if two values are equal

void fetch(char *instruction, char program[50][100]);
int  loadProgram(char program[50][100]);
void execute(char *op, char *arg1, char *arg2, char program[50][100]);
void logInstruction(FILE *logFile, char *op, char *arg1, char *arg2, char program[50][100], int pcBeforeExec);
int getValue(char *arg);
void incrementPC(int *pc);

FILE *logFile;  // Global file pointer for log.txt


// from the .txt file saves all the instruction in into program[][]
int loadProgram(char program[50][100]) {

    //opens the program file in read only mode
    FILE *fp = fopen("programs\\average.txt", "r");

    if (fp == NULL) {
        printf("Error opening file!\n");
        return -1;
    }

    int count = 0;
    while (fgets(program[count], 100, fp) != NULL && count < 50)  {
        program[count][strcspn(program[count], "\n")] = 0;
        if (program[count][0] == ';') continue;  // ← skip comment lines
        count++;
    }

    fclose(fp);
    return count;
}


//fetches the lines from program[PC] to instr
void fetch(char *instruction, char program[50][100]) {

    //if pc is out of range stops
    if (PC < 0 || PC >= 50) {
        printf("Program counter out of bounds\n");
        running = 0;
        return;
    }

    //copies 1 sentence in instr from program
    strcpy(instruction, program[PC]);
}


//makes it possible to give ADD A B and ADD A 5 by making the string into a number
int getValue(char *arg) {

    if (arg == NULL)
        return 0;
    else if (strcmp(arg, "A") == 0)
        return A;
    else if (strcmp(arg, "B") == 0)
        return B;
    else if (strcmp(arg, "C") == 0)
        return C;
    else
        return atoi(arg);
}


//does all the instructions like ADD SUB MUL etc (opcpdes)
void execute(char *op, char *arg1, char *arg2, char program[50][100]) {

    if (strcmp(op, "LOAD") == 0) {

        int val = atoi(arg2);
        if (strcmp(arg1, "A") == 0)
            A = val;
        else if (strcmp(arg1, "B") == 0)
            B = val;
        else if (strcmp(arg1, "C") == 0)
            C = val;

    }else if (strcmp(op, "ADD") == 0) {

        int val = getValue(arg2);
        if (strcmp(arg1, "A") == 0)
            A = A + val;
        else if (strcmp(arg1, "B") == 0)
            B = B + val;
        else if (strcmp(arg1, "C") == 0)
            C = C + val;

    }else if (strcmp(op, "SUB") == 0) {

        int val = getValue(arg2);
        if (strcmp(arg1, "A") == 0)
            A = A - val;
        else if (strcmp(arg1, "B") == 0)
            B = B - val;
        else if (strcmp(arg1, "C") == 0)
            C = C - val;

    }else if (strcmp(op, "MUL") == 0) {

        int val = getValue(arg2);
        if (strcmp(arg1, "A") == 0)
            A = A * val;
        else if (strcmp(arg1, "B") == 0)
            B = B * val;
        else if (strcmp(arg1, "C") == 0)
            C = C * val;

    }else if (strcmp(op, "DIV") == 0) {

        int val = getValue(arg2);
        if (val == 0) {
            printf("Error: Division by zero at line %d\n", PC);
            running = 0;
            return;
        }
        if (strcmp(arg1, "A") == 0)
            A = A / val;
        else if (strcmp(arg1, "B") == 0)
            B = B / val;
        else if (strcmp(arg1, "C") == 0)
            C = C / val;

    }else if (strcmp(op, "MOD") == 0) {

        int val = getValue(arg2);
        if (val == 0) {
            printf("Error: Modulo by zero at line %d\n", PC);
            running = 0;
            return;
        }
        if (strcmp(arg1, "A") == 0)
            A = A % val;
        else if (strcmp(arg1, "B") == 0)
            B = B % val;
        else if (strcmp(arg1, "C") == 0)
            C = C % val;

    }else if (strcmp(op, "STORE") == 0) {

        int index = atoi(arg2);
        if (index < 0 || index >= 100) {
            printf("Error: Invalid memory index %d at line %d\n", index, PC);
            running = 0;
            return;
        }
        if (strcmp(arg1, "A") == 0)
            memory[index] = A;
        else if (strcmp(arg1, "B") == 0)
            memory[index] = B;
        else if (strcmp(arg1, "C") == 0)
            memory[index] = C;

    }else if (strcmp(op, "PRINT") == 0) {

        if (strcmp(arg1, "A") == 0)
            printf("%d\n", A);
        else if (strcmp(arg1, "B") == 0)
            printf("%d\n", B);
        else if (strcmp(arg1, "C") == 0)
            printf("%d\n", C);

    }else if (strcmp(op, "JMP") == 0) {

        int target = atoi(arg1);
        PC = target;

    }else if (strcmp(op, "CMP") == 0) {

        int val = getValue(arg2);
        if (strcmp(arg1, "A") == 0) ZF = (A == val) ? 1 : 0;
        else if (strcmp(arg1, "B") == 0) ZF = (B == val) ? 1 : 0;
        else if (strcmp(arg1, "C") == 0) ZF = (C == val) ? 1 : 0;

    }else if (strcmp(op, "JZ") == 0) {

        int target = atoi(arg1);
        if (ZF == 1) {
            PC = target;
        }

    }else if (strcmp(op, "HALT") == 0) {

        running = 0;

    }else {

        printf("Error: Invalid instruction at line %d -> %s\n", PC, program[PC]);
        running = 0;
    }
}


//writes each instruction line by line to log.txt after each execution
void logInstruction(FILE *logFile, char *op, char *arg1, char *arg2, char program[50][100], int pcBeforeExec) {

    fprintf(logFile, "Executed %s", program[pcBeforeExec]);

    if (strcmp(op, "LOAD") == 0) {

        if (strcmp(arg1,"A")==0)
            fprintf(logFile," -> A=%d", A);
        else if (strcmp(arg1,"B")==0)
            fprintf(logFile," -> B=%d", B);
        else if (strcmp(arg1,"C")==0)
            fprintf(logFile," -> C=%d", C);

    }else if (strcmp(op,"ADD")==0 || strcmp(op,"SUB")==0) {

        fprintf(logFile," -> A=%d, B=%d, C=%d", A, B, C);

    }else if (strcmp(op, "STORE") == 0) {

        int index = atoi(arg2);
        int valueToStore = 0;
        if (strcmp(arg1, "A") == 0)
            valueToStore = A;
        else if (strcmp(arg1, "B") == 0)
            valueToStore = B;
        else if (strcmp(arg1, "C") == 0)
            valueToStore = C;
        fprintf(logFile, " -> memory[%d]=%d", index, valueToStore);

    }else if (strcmp(op,"PRINT")==0) {

        fprintf(logFile," -> printed %s", arg1);

    }else if (strcmp(op,"HALT")==0) {

        fprintf(logFile," -> CPU halted");

    }else if (strcmp(op,"MUL")==0 || strcmp(op,"DIV")==0 || strcmp(op,"MOD")==0) {

        fprintf(logFile," -> A=%d, B=%d, C=%d", A, B, C);

    }else if (strcmp(op,"JMP")==0) {

        fprintf(logFile," -> jumped to line %d", atoi(arg1));

    }else if (strcmp(op,"JZ")==0) {

        if (ZF==1)
            fprintf(logFile," -> ZF=1, jumped to line %d", atoi(arg1));
        else
            fprintf(logFile," -> ZF=0, no jump");

    }

    fprintf(logFile,"\n");
    fflush(logFile);

}


//Just wanted to use call by reference feature for my project ;)
void incrementPC(int *pc) {

    (*pc)++;

}


int main() {

    printf("================================\n");
    printf("  MISCS - CPU Simulator v1.0   \n");
    printf("  Karan Joy Kundu | KUET 2024  \n");
    printf("================================\n");
    printf("\n");
    printf("1. Load program.txt\n");
    printf("2. Run simulator\n");
    printf("3. Exit\n");
    printf("\nOutput:\n");
    printf("--------------------------------\n");


    char program[50][100];
    if (loadProgram(program) == -1) return 1;


    logFile = fopen("logs\\log.txt", "w");

    if (logFile == NULL) {
        printf("Error opening log file!\n");
        return 1;
    }


    while (running) {

        char instr[100];
        int pcBeforeExec = PC;

        fetch(instr, program);

        char *op   = strtok(instr, " ");
        char *arg1 = strtok(NULL, " ");
        char *arg2 = strtok(NULL, " ");

        //if any other register is inputed instead of A B C, prints invalid
        if (arg1 != NULL && strcmp(op, "JMP") != 0 && strcmp(op, "JZ")  != 0 && strcmp(arg1, "A") != 0 && strcmp(arg1, "B") != 0 && strcmp(arg1, "C") != 0) {
            printf("Error: Invalid register '%s' at line %d\n", arg1, PC);
            running = 0;
            continue;
        }

        incrementPC(&PC); //goes to next line
        execute(op, arg1, arg2, program);

        logInstruction(logFile, op, arg1, arg2, program, pcBeforeExec);

    }

    fclose(logFile);

    printf("--------------------------------\n");
    printf("Execution complete. Log saved.\n");

    return 0;
}
