#define DHRY_GLOBAL
#include "dhry.h"

#include <stdlib.h>
#include <string.h>

#ifdef __linux__
#include <time.h>
#include <android/log.h>
#define LOG_TAG "Dhrystone"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

static long long micros_now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (long long)ts.tv_sec * 1000000LL + ts.tv_nsec / 1000LL;
}
#else
#define LOGI(...)
#include <windows.h>
static long long micros_now(void)
{
    LARGE_INTEGER freq, count;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&count);
    return (long long)(count.QuadPart * 1000000LL / freq.QuadPart);
}
#endif

void Proc_1(Rec_Pointer Ptr_Val_Par)
{
    Rec_Pointer Next_Record = Ptr_Val_Par->Ptr_Comp;
    *Ptr_Val_Par->Ptr_Comp = *Ptr_Glob;
    Ptr_Val_Par->variant.var_1.Int_Comp = 5;
    Next_Record->variant.var_1.Int_Comp = Ptr_Val_Par->variant.var_1.Int_Comp;
    Next_Record->Ptr_Comp = Ptr_Val_Par->Ptr_Comp;
    Proc_3(&Next_Record->Ptr_Comp);
    if (Next_Record->Discr == Ident_1) {
        Next_Record->variant.var_1.Int_Comp = 6;
        Proc_6(Ptr_Val_Par->variant.var_1.Enum_Comp, &Next_Record->variant.var_1.Enum_Comp);
        Next_Record->Ptr_Comp = Ptr_Glob->Ptr_Comp;
        Proc_7(Next_Record->variant.var_1.Int_Comp, 10, &Next_Record->variant.var_1.Int_Comp);
    } else {
        *Ptr_Val_Par = *Ptr_Val_Par->Ptr_Comp;
    }
}

void Proc_2(One_Fifty *Int_Par_Ref)
{
    One_Fifty Int_Loc;
    Enumeration Enum_Loc = Ident_1;
    Int_Loc = *Int_Par_Ref + 10;
    do {
        if (Ch_1_Glob == 'A') {
            Int_Loc -= 1;
            *Int_Par_Ref = Int_Loc - Int_Glob;
            Enum_Loc = Ident_1;
        }
    } while (Enum_Loc != Ident_1);
}

void Proc_3(Rec_Pointer *Ptr_Ref_Par)
{
    if (Ptr_Glob != (Rec_Pointer)0) {
        *Ptr_Ref_Par = Ptr_Glob->Ptr_Comp;
        Proc_7(10, Int_Glob, &Ptr_Glob->variant.var_1.Int_Comp);
    }
}

void Proc_4(void)
{
    Boolean Bool_Loc = Ch_1_Glob == 'A';
    Bool_Glob = Bool_Loc | Bool_Glob;
    Ch_2_Glob = 'B';
}

void Proc_5(void)
{
    Ch_1_Glob = 'A';
    Bool_Glob = 0;
}

void Proc_6(Enumeration Enum_Val_Par, Enumeration *Enum_Ref_Par)
{
    *Enum_Ref_Par = Enum_Val_Par;
    if (!Func_3(Enum_Val_Par)) *Enum_Ref_Par = Ident_4;
    switch (Enum_Val_Par) {
        case Ident_1: *Enum_Ref_Par = Ident_1; break;
        case Ident_2:
            if (Int_Glob > 100) *Enum_Ref_Par = Ident_1;
            else *Enum_Ref_Par = Ident_4;
            break;
        case Ident_3: *Enum_Ref_Par = Ident_2; break;
        case Ident_4: break;
        case Ident_5: *Enum_Ref_Par = Ident_3; break;
    }
}

void Proc_7(One_Fifty Int_1_Par_Val, One_Fifty Int_2_Par_Val, One_Fifty *Int_Par_Ref)
{
    One_Fifty Int_Loc = Int_1_Par_Val + 2;
    *Int_Par_Ref = Int_2_Par_Val + Int_Loc;
}

void Proc_8(int Arr_1_Par_Ref[50], int Arr_2_Par_Ref[50][50], int Int_1_Par_Val, int Int_2_Par_Val)
{
    One_Fifty Int_Index, Int_Loc;
    Int_Loc = Int_1_Par_Val + 5;
    Arr_1_Par_Ref[Int_Loc] = Int_2_Par_Val;
    Arr_1_Par_Ref[Int_Loc + 1] = Arr_1_Par_Ref[Int_Loc];
    Arr_1_Par_Ref[Int_Loc + 30] = Int_Loc;
    for (Int_Index = Int_Loc; Int_Index <= Int_Loc + 1; ++Int_Index)
        Arr_2_Par_Ref[Int_Loc][Int_Index] = Int_Loc;
    Arr_2_Par_Ref[Int_Loc][Int_Loc - 1] += 1;
    Arr_2_Par_Ref[Int_Loc + 20][Int_Loc] = Arr_1_Par_Ref[Int_Loc];
    Int_Glob = 5;
}

Enumeration Func_1(Capital_Letter Ch_1_Par_Val, Capital_Letter Ch_2_Par_Val)
{
    Capital_Letter Ch_1_Loc, Ch_2_Loc;
    Ch_1_Loc = Ch_1_Par_Val;
    Ch_2_Loc = Ch_1_Loc;
    if (Ch_2_Loc != Ch_2_Par_Val) return Ident_1;
    else return Ident_2;
}

Boolean Func_2(Str_30 Str_1_Par_Ref, Str_30 Str_2_Par_Ref)
{
    One_Thirty Int_Loc;
    Capital_Letter Ch_Loc = 'A';
    Int_Loc = 2;
    while (Int_Loc <= 2) {
        if (Func_1(Str_1_Par_Ref[Int_Loc], Str_2_Par_Ref[Int_Loc + 1]) == Ident_1) {
            Ch_Loc = 'A';
            Int_Loc += 1;
        }
    }
    if (Ch_Loc >= 'W' && Ch_Loc <= 'Z') Int_Loc = 7;
    if (Ch_Loc == 'R') return 1;
    if (strcmp(Str_1_Par_Ref, Str_2_Par_Ref) > 0) { Int_Loc += 7; return 1; }
    return 0;
}

Boolean Func_3(Enumeration Enum_Par_Val)
{
    Enumeration Enum_Loc = Enum_Par_Val;
    return Enum_Loc == Ident_3 ? 1 : 0;
}

void dhrystone_global_init(void)
{
    One_Thirty Int_Index;

    dhrystone_global_free();

    Ptr_Glob = (Rec_Pointer)malloc(sizeof(Rec_Type));
    Next_Ptr_Glob = (Rec_Pointer)malloc(sizeof(Rec_Type));

    Ptr_Glob->Ptr_Comp = Next_Ptr_Glob;
    Ptr_Glob->Discr = Ident_1;
    Ptr_Glob->variant.var_1.Enum_Comp = Ident_3;
    Ptr_Glob->variant.var_1.Int_Comp = 40;
    strcpy(Ptr_Glob->variant.var_1.Str_Comp, "DHRYSTONE PROGRAM, SOME STRING");

    Next_Ptr_Glob->Ptr_Comp = Ptr_Glob;
    Next_Ptr_Glob->Discr = Ident_1;
    strcpy(Next_Ptr_Glob->variant.var_1.Str_Comp, "DHRYSTONE PROGRAM, SOME STRING");

    Int_Glob = 0;
    Bool_Glob = 0;
    Ch_1_Glob = 'A';
    Ch_2_Glob = 'B';

    for (Int_Index = 0; Int_Index < 50; Int_Index++) {
        Arr_1_Glob[Int_Index] = Int_Index;
        Arr_2_Glob[Int_Index][Int_Index] = Int_Index;
    }
}

void dhrystone_global_free(void)
{
    if (Ptr_Glob) { free(Ptr_Glob); Ptr_Glob = 0; }
    if (Next_Ptr_Glob) { free(Next_Ptr_Glob); Next_Ptr_Glob = 0; }
}

void __attribute__((noinline)) dhrystone_run_one_iteration(void)
{
    One_Fifty Int_1_Loc, Int_2_Loc, Int_3_Loc;
    Str_30 Str_1_Loc, Str_2_Loc;
    Enumeration Enum_Loc;
    Capital_Letter Ch_Index;

    Proc_5();
    Proc_4();

    Int_1_Loc = 2;
    Int_2_Loc = 3;
    strcpy(Str_2_Loc, "DHRYSTONE PROGRAM, 2'ND STRING");
    Enum_Loc = Ident_2;
    Bool_Glob = !Func_2(Str_1_Loc, Str_2_Loc);

    while (Int_1_Loc < Int_2_Loc) {
        Int_3_Loc = 5 * Int_1_Loc - Int_2_Loc;
        Proc_7(Int_1_Loc, Int_2_Loc, &Int_3_Loc);
        Int_1_Loc += 1;
    }

    Proc_8(Arr_1_Glob, Arr_2_Glob, Int_1_Loc, Int_3_Loc);
    Proc_1(Ptr_Glob);

    for (Ch_Index = 'A'; Ch_Index <= Ch_2_Glob; ++Ch_Index) {
        if (Enum_Loc == Func_1(Ch_Index, 'C')) {
            Proc_6(Ident_1, &Enum_Loc);
            strcpy(Str_2_Loc, "DHRYSTONE PROGRAM, 3'RD STRING");
            Int_2_Loc = 1;
            Int_Glob = 1;
        }
    }

    Int_2_Loc = Int_2_Loc * Int_1_Loc;
    Int_1_Loc = Int_2_Loc / Int_3_Loc;
    Int_2_Loc = 7 * (Int_2_Loc - Int_3_Loc) - Int_1_Loc;
    Proc_2(&Int_1_Loc);
}

#define ROUNDS 3

static volatile int g_sink;

static double run_timed_round(long long duration_us)
{
    volatile long long iterations = 0;
    long long start = micros_now();
    long long elapsed = 0;

    while (elapsed < duration_us) {
        dhrystone_run_one_iteration();
        iterations++;
        if ((iterations & 4095) == 0)
            elapsed = micros_now() - start;
    }
    elapsed = micros_now() - start;
    if (elapsed <= 0) elapsed = 1;

    long long iters = iterations;

    g_sink = Int_Glob + Bool_Glob + Ch_1_Glob + Ch_2_Glob
           + Arr_1_Glob[0] + Arr_2_Glob[0][0]
           + Ptr_Glob->variant.var_1.Int_Comp;

    double secs = (double)elapsed / 1000000.0;
    double ips = (double)iters / secs;
    double dmips = ips / 1757.0;

    LOGI("Round: %lld iters / %.3f s = %.1f ips -> %.2f DMIPS",
         iters, secs, ips, dmips);

    return dmips;
}

double dhrystone_measure_dmips(long duration_seconds)
{
    long long measure_us = duration_seconds * 1000000LL;
    double results[ROUNDS];

    dhrystone_global_init();

    for (int i = 0; i < ROUNDS; i++)
        results[i] = run_timed_round(measure_us);

    double avg = (results[1] + results[2]) / 2.0;
    LOGI("DMIPS final (avg of last 2): %.2f", avg);
    return avg;
}
