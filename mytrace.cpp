// Name:- Paras Moond Entry No. :- 2024CSB1139
// This file is a PIN Tool 
// It observes a program while it runs and logs memory accesses
// The tool instruments each instruction using PIN 
// and logs memory read and write operations along with their addresses 
// during program execution.

#include "pin.H"
#include <fstream>
using namespace std;

ofstream out;

// Function to log memory read
VOID RecordMemRead(VOID *ip, VOID *addr) {
    out << "R " << ip << " " << addr << endl;
}

// Function to log memory write
VOID RecordMemWrite(VOID *ip, VOID *addr) {
    out << "W " << ip << " " << addr << endl;
}

// Instrumentation function
VOID Instruction(INS ins, VOID *v) {
    if (INS_IsMemoryRead(ins)) {
        INS_InsertPredicatedCall(
            ins, IPOINT_BEFORE, (AFUNPTR)RecordMemRead,
            IARG_INST_PTR,
            IARG_MEMORYREAD_EA,
            IARG_END);
    }

    if (INS_IsMemoryWrite(ins)) {
        INS_InsertPredicatedCall(
            ins, IPOINT_BEFORE, (AFUNPTR)RecordMemWrite,
            IARG_INST_PTR,
            IARG_MEMORYWRITE_EA,
            IARG_END);
    }
}

// Finalization
VOID Fini(INT32 code, VOID *v) {
    out.close();
}

int main(int argc, char *argv[]) {
    if (PIN_Init(argc, argv)) return 1;

    out.open("trace.txt");

    INS_AddInstrumentFunction(Instruction, 0);
    PIN_AddFiniFunction(Fini, 0);

    PIN_StartProgram();
    return 0;
}