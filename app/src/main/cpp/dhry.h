#ifndef DHRY_H
#define DHRY_H

typedef enum {
    Ident_1, Ident_2, Ident_3, Ident_4, Ident_5
} Enumeration;

typedef int One_Thirty;
typedef int One_Fifty;
typedef char Capital_Letter;
typedef int Boolean;
typedef char Str_30[31];
typedef char Str_31[31];

typedef struct record {
    struct record *Ptr_Comp;
    Enumeration Discr;
    union {
        struct { Enumeration Enum_Comp; int Int_Comp; Str_31 Str_Comp; } var_1;
        struct { Enumeration E_Comp_2; Str_31 Str_2_Comp; } var_2;
        struct { char Ch_1_Comp; char Ch_2_Comp; } var_3;
    } variant;
} Rec_Type;

typedef Rec_Type *Rec_Pointer;

#ifdef DHRY_GLOBAL
#define GLOBAL
#else
#define GLOBAL extern
#endif

GLOBAL Rec_Pointer Ptr_Glob, Next_Ptr_Glob;
GLOBAL int Int_Glob;
GLOBAL Boolean Bool_Glob;
GLOBAL char Ch_1_Glob, Ch_2_Glob;
GLOBAL int Arr_1_Glob[50];
GLOBAL int Arr_2_Glob[50][50];

void Proc_1(Rec_Pointer Ptr_Val_Par);
void Proc_2(One_Fifty *Int_Par_Ref);
void Proc_3(Rec_Pointer *Ptr_Ref_Par);
void Proc_4(void);
void Proc_5(void);
void Proc_6(Enumeration Enum_Val_Par, Enumeration *Enum_Ref_Par);
void Proc_7(One_Fifty Int_1_Par_Val, One_Fifty Int_2_Par_Val, One_Fifty *Int_Par_Ref);
void Proc_8(int Arr_1_Par_Ref[50], int Arr_2_Par_Ref[50][50], int Int_1_Par_Val, int Int_2_Par_Val);
Enumeration Func_1(Capital_Letter Ch_1_Par_Val, Capital_Letter Ch_2_Par_Val);
Boolean Func_2(Str_30 Str_1_Par_Ref, Str_30 Str_2_Par_Ref);
Boolean Func_3(Enumeration Enum_Par_Val);

void dhrystone_global_init(void);
void dhrystone_global_free(void);
void dhrystone_run_one_iteration(void);

double dhrystone_measure_dmips(long duration_seconds);

#endif
