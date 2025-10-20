 #include <windows.h>
 #include <stdlib.h>
 #include <math.h>
 extern char *RS,*RSA,*C,*IZ;
 extern UINT *LN,*R,*Z,*SE,*F,*st,*LL,*TT,*S,*OBL1,*OBL2,*OBL3,*OBL4,*ATOBL,*vdannie,*tekisi;
 extern UINT mem(UINT);
 extern UINT text1(UINT*);
 extern UINT text2(UINT*);
 extern UINT ist;
 extern UINT isi;
 extern UINT convchisl(UINT);
 extern UINT losint(INT);
 extern UINT loschisl(UINT);
 extern double losplav(UINT);
 extern UINT doublos(double);
 extern UINT intlos(int);
 extern UINT smtabl(UINT,UINT,UINT);
 extern UINT sravn(UINT,UINT);
 extern int chislnol(UINT);
 extern void F126(void);
 extern void F50(void);
 extern void F201(void);
 extern void F211(void);
 extern UINT element(UINT*,UINT);
 extern UINT kopijamatr(UINT);
 extern UINT sffx(UINT,UINT);
 extern UINT prfx(UINT,UINT);
 extern double chisld(UINT);
 extern int chisli(UINT);
 extern int intchisl(UINT);
 extern double* getmasd(UINT);
 extern int* getmasi(UINT);
 extern UINT regmasd(double*);
 extern UINT regmasi(int*);
 extern void otmv(UINT,UINT);
 extern void ishv(UINT);
 extern void otmr(UINT,UINT);
 extern void ishr(UINT);
 extern void chislr(UINT,UINT,UINT);
 extern void chislv(UINT,UINT,UINT);
 extern UINT novrebro(UINT,UINT,UINT,UINT);
 extern UINT grcopy(UINT,int,int);
 extern UINT grafcopy(UINT);
 extern UINT smtabl(UINT,UINT,UINT);
 extern void opr(UINT,UINT);
 extern void(* inter2[])();
 void pustpust(void);
 void pustpust()
 {
  return;
 }
void plusmatr(void);
void dostij(void);
void Dostij(void);
void silbnkomp(void);
void grafkondens(void);
void plusmatr(void) 
{UINT a1, a2, a13, a14, a15, a16, a17, a18, a19, a20, a22; 
int a4, a5, a7, a8, a10, a12; 
UINT *a9, *a11; 
a1 = *(vdannie);
a2 = *(vdannie + 1);
a4 = ((int)Z[a1]) - 4;
a4 = a4 >> 1;
a5 = ((int)Z[a2]) - 4;
a5 = a5 >> 1;
if(a4 != a5)
 goto label1;
a18 = Z[a1 + 2];
a7 = ((int)Z[a18]) - 4;
a7 = a7 >> 1;
a19 = Z[a2 + 2];
a8 = ((int)Z[a19]) - 4;
a8 = a8 >> 1;
if(a7 != a8)
 goto label1;
a9 = st;
a10 = 0;
goto label3;
label4:
a10 ++;
label3:
if(a10 > a4 - 1)
 goto label2;
a11 = st;
a12 = 0;
a20 = (a10 * 2) + 2;
a13 = Z[a1 + a20];
a14 = Z[a2 + a20];
goto label6;
label7:
a12 ++;
label6:
if(a12 > a7 - 1)
 goto label5;
a22 = (a12 * 2) + 2;
a15 = doublos((chisld(Z[a13 + a22])) + (chisld(Z[a14 + a22])));
*(st) = a15;
st ++;
goto label7;
label5:
a16 = text1(a11);
*(st) = a16;
st ++;
goto label4;
label2:
a17 = text1(a9);
*(vdannie) = a17;
st = vdannie;
st ++;
return;
label1:
ist = 0;
return;
}
void dostij(void) 
{UINT a1, a2, a3, a6, a8, a12, a14, a15, a16, a17, a19, a21, a22, a23, a24; 
UINT *a7, *a9; 
int a10, a11; 
a1 = *(vdannie);
a2 = *(vdannie + 1);
a7 = st;
*(st) = 0x00200104;
st ++;
otmv(a1,text1(a7));
a9 = st;
*(st) = a2;
st ++;
a8 = text1(a9);
a3 = a8;
a6 = 0x00200119;
a10 = 0;
a11 = 1;
label2:
if(a11 != 1)
goto label5;
if(a8 == 0x00200119)
goto label4;
a12 = a8;
label6:
a12 = a12 + 2;
a14 = Z[a12];
if(a14 & 0x80000000)
goto label4;
a15 = Z[a14 + 4];
a16 = Z[a14 + 6];
if(a15 == 0x00200119)
goto label6;
label7:
a15 = a15 + 2;
a16 = a16 + 2;
if(Z[a15] & 0x80000000)
goto label6;
a17 = (Z[a15]) - 2;
a19 = Z[a17 + 2];
a21 = Z[a19 + 2];
if(a21 != 0x0020045B)
goto label7;
a22 = a19 + 2;
Z[a22] = 0x00200105;
a23 = sffx(a3,a17);
a3 = a23;
a24 = sffx(a6,a17);
a6 = a24;
goto label7;
label5:
if(a11 != 2)
goto label4;
if(a6 == 0x00200119)
goto label8;
a8 = a6;
a6 = 0x00200119;
a10 = 1;
goto label4;
label8:
ishv(a1);
opr(*(vdannie + 2),a3);
ist = 1;
return;
label4:
if(a10 != 1)
goto label9;
a10 = 0;
a11 = 1;
goto label2;
label9:
if(2 <= a11)
goto label10;
a11 ++;
goto label2;
label10:
ist = 0;
return;
}
void Dostij(void) 
{UINT a1, a2, a3, a6, a8, a12, a14, a15, a16, a17, a19, a21, a22, a23, a24; 
UINT *a7, *a9; 
int a10, a11; 
a1 = *(vdannie);
a2 = *(vdannie + 1);
a7 = st;
*(st) = 0x00200104;
st ++;
otmv(a1,text1(a7));
a9 = st;
*(st) = a2;
st ++;
a8 = text1(a9);
a3 = a8;
a6 = 0x00200119;
a10 = 0;
a11 = 1;
label2:
if(a11 != 1)
goto label5;
if(a8 == 0x00200119)
goto label4;
a12 = a8;
label6:
a12 = a12 + 2;
a14 = Z[a12];
if(a14 & 0x80000000)
goto label4;
a15 = Z[a14 + 8];
a16 = Z[a14 + 6];
if(a15 == 0x00200119)
goto label6;
label7:
a15 = a15 + 2;
a16 = a16 + 2;
if(Z[a15] & 0x80000000)
goto label6;
a17 = (Z[a15]) - 2;
a19 = Z[a17 + 2];
a21 = Z[a19 + 2];
if(a21 != 0x0020045B)
goto label7;
a22 = a19 + 2;
Z[a22] = 0x00200105;
a23 = sffx(a3,a17);
a3 = a23;
a24 = sffx(a6,a17);
a6 = a24;
goto label7;
label5:
if(a11 != 2)
goto label4;
if(a6 == 0x00200119)
goto label8;
a8 = a6;
a6 = 0x00200119;
a10 = 1;
goto label4;
label8:
ishv(a1);
opr(*(vdannie + 2),a3);
ist = 1;
return;
label4:
if(a10 != 1)
goto label9;
a10 = 0;
a11 = 1;
goto label2;
label9:
if(2 <= a11)
goto label10;
a11 ++;
goto label2;
label10:
ist = 0;
return;
}
void silbnkomp(void) 
{UINT a1, a2, a3, a5, a6, a8, a10, a14, a16, a17, a18, a19, a21, a23, a24, a25, a26, a28, a29, a31, a32, a33, a34, a36, a38, a39, a40, a41, a43; 
UINT *a9, *a11; 
int a12, a13; 
a1 = *(vdannie);
a2 = *(vdannie + 1);
a9 = st;
*(st) = 0x00200104;
st ++;
*(st) = 0x00200104;
st ++;
otmv(a1,text1(a9));
a11 = st;
*(st) = a2;
st ++;
a10 = text1(a11);
a3 = a10;
a5 = a10;
a6 = 0x00200119;
a8 = a6;
a12 = 0;
a13 = 1;
label2:
if(a13 != 1)
goto label5;
if(a5 == 0x00200119)
goto label6;
a14 = a5;
label7:
a14 = a14 + 2;
a16 = Z[a14];
if(a16 & 0x80000000)
goto label6;
a17 = Z[a16 + 8];
a18 = Z[a16 + 6];
if(a17 == 0x00200119)
goto label7;
label8:
a17 = a17 + 2;
a18 = a18 + 2;
if(Z[a17] & 0x80000000)
goto label7;
a19 = (Z[a17]) - 2;
a21 = Z[a19 + 2];
a23 = Z[a21 + 2];
if(a23 != 0x0020045B)
goto label8;
a24 = a21 + 2;
Z[a24] = 0x00200105;
a25 = Z[a21 + 4];
if(a25 != 0x00200105)
goto label9;
a26 = sffx(a3,a19);
goto label10;
label9:
a26 = a3;
label10:
a3 = a26;
a28 = sffx(a6,a19);
a6 = a28;
goto label8;
label6:
if(a10 == 0x00200119)
goto label4;
a29 = a10;
label11:
a29 = a29 + 2;
a31 = Z[a29];
if(a31 & 0x80000000)
goto label4;
a32 = Z[a31 + 4];
a33 = Z[a31 + 6];
if(a32 == 0x00200119)
goto label11;
label12:
a32 = a32 + 2;
a33 = a33 + 2;
if(Z[a32] & 0x80000000)
goto label11;
a34 = (Z[a32]) - 2;
a36 = Z[a34 + 2];
a38 = Z[a36 + 4];
if(a38 != 0x0020045B)
goto label12;
a39 = a36 + 4;
Z[a39] = 0x00200105;
a40 = Z[a36 + 2];
if(a40 != 0x00200105)
goto label13;
a41 = sffx(a3,a34);
goto label14;
label13:
a41 = a3;
label14:
a3 = a41;
a43 = sffx(a8,a34);
a8 = a43;
goto label12;
label5:
if(a13 != 2)
goto label15;
if(a6 == 0x00200119)
goto label16;
a5 = a6;
a6 = 0x00200119;
a12 = 1;
label16:
if(a8 == 0x00200119)
goto label4;
a10 = a8;
a8 = 0x00200119;
a12 = 1;
goto label4;
label15:
if(a13 != 3)
goto label4;
if(a6 != 0x00200119)
goto label4;
if(a8 != 0x00200119)
goto label4;
ishv(a1);
opr(*(vdannie + 2),a3);
ist = 1;
return;
label4:
if(a12 != 1)
goto label17;
a12 = 0;
a13 = 1;
goto label2;
label17:
if(3 <= a13)
goto label18;
a13 ++;
goto label2;
label18:
ist = 0;
return;
}
void grafkondens(void) 
{UINT a1, a2, a4, a5, a6, a7, a9, a10, a13, a18, a19, a21, a24, a26, a27, a28, a29, a31, a33, a34, a35, a36, a38, a39, a41, a42, a43, a44, a46, a48, a49, a50, a51, a53, a54, a56, a57, a58, a60, a61, a63, a65, a66, a67, a69, a71, a72, a73, a75, a76, a77, a78, a80, a81, a83, a84, a85; 
int a8, a22, a23; 
UINT *a11, *a15, *a16, *a17, *a59, *a68; 
a1 = *(vdannie);
a2 = 0x00200119;
a11 = st;
*(st) = 0x00200104;
st ++;
*(st) = 0x00200104;
st ++;
*(st) = 0x00200104;
st ++;
otmv(a1,text1(a11));
a4 = a1 + 2;
a13 = Z[a4];
a15 = st;
*(st) = a13;
st ++;
a5 = text1(a15);
a16 = st;
*(st) = a13;
st ++;
a6 = text1(a16);
a17 = st;
*(st) = a13;
st ++;
a7 = text1(a17);
a18 = Z[a13 + 2];
a19 = a18 + 2;
Z[a19] = a4;
a21 = a18 + 4;
Z[a21] = a4;
a8 = 1;
a9 = a2;
a22 = 0;
a10 = a2;
a23 = 1;
label3:
if(a23 != 1)
goto label6;
if(a6 == 0x00200119)
goto label7;
a24 = a6;
label8:
a24 = a24 + 2;
a26 = Z[a24];
if(a26 & 0x80000000)
goto label7;
a27 = Z[a26 + 4];
a28 = Z[a26 + 6];
if(a27 == 0x00200119)
goto label8;
label9:
a27 = a27 + 2;
a28 = a28 + 2;
if(Z[a27] & 0x80000000)
goto label8;
a29 = (Z[a27]) - 2;
a31 = Z[a29 + 2];
a33 = Z[a31 + 4];
if(sravn(a33,a4) == 1)
goto label9;
a34 = a31 + 4;
Z[a34] = a4;
a35 = Z[a31 + 2];
if(sravn(a35,a4) == 0)
goto label10;
a36 = sffx(a7,a29);
goto label11;
label10:
a36 = a7;
label11:
a7 = a36;
a38 = sffx(a10,a29);
a10 = a38;
goto label9;
label7:
if(a5 == 0x00200119)
goto label5;
a39 = a5;
label12:
a39 = a39 + 2;
a41 = Z[a39];
if(a41 & 0x80000000)
goto label5;
a42 = Z[a41 + 8];
a43 = Z[a41 + 10];
if(a42 == 0x00200119)
goto label12;
label13:
a42 = a42 + 2;
a43 = a43 + 2;
if(Z[a42] & 0x80000000)
goto label12;
a44 = (Z[a42]) - 2;
a46 = Z[a44 + 2];
a48 = Z[a46 + 2];
if(sravn(a48,a4) == 1)
goto label13;
a49 = a46 + 2;
Z[a49] = a4;
a50 = Z[a46 + 4];
if(sravn(a50,a4) == 0)
goto label14;
a51 = sffx(a7,a44);
goto label15;
label14:
a51 = a7;
label15:
a7 = a51;
a53 = sffx(a9,a44);
a9 = a53;
goto label13;
label6:
if(a23 != 2)
goto label16;
if(a10 == 0x00200119)
goto label17;
a6 = a10;
a10 = 0x00200119;
a22 = 1;
label17:
if(a9 == 0x00200119)
goto label5;
a5 = a9;
a9 = 0x00200119;
a22 = 1;
goto label5;
label16:
if(a23 != 3)
goto label18;
if(a9 != 0x00200119)
goto label5;
if(a10 != 0x00200119)
goto label5;
if(a7 == 0x00200119)
goto label20;
a54 = a7;
label21:
a54 = a54 + 2;
a56 = Z[a54];
if(a56 & 0x80000000)
goto label20;
a57 = Z[a56 + 2];
a58 = a57 + 6;
Z[a58] = intlos(a8);
goto label21;
label20:
a8 ++;
a59 = st;
*(st) = a7;
st ++;
*(st) = 0x00200119;
st ++;
*(st) = 0x00200119;
st ++;
*(st) = 0x00200119;
st ++;
*(st) = 0x00200119;
st ++;
a2 = sffx(a2,text1(a59));
a60 = a4;
label19:
a60 = a60 + 2;
if(Z[a60] & 0x80000000)
goto label5;
a61 = Z[a60];
a63 = Z[a61 + 2];
if(Z[a63 + 6] != 0x0020045B)
goto label19;
a4 = a60;
a65 = a63 + 2;
Z[a65] = a60;
a66 = a63 + 4;
Z[a66] = a60;
a68 = st;
*(st) = a61;
st ++;
a67 = text1(a68);
a5 = a67;
a6 = a67;
a7 = a67;
a22 = 1;
goto label5;
label18:
if(a23 != 4)
goto label23;
if(a2 == 0x00200119)
goto label5;
a69 = a2;
label24:
a69 = a69 + 2;
a71 = Z[a69];
if(a71 & 0x80000000)
goto label5;
a73 = Z[a71 + 2];
if(a73 == 0x00200119)
goto label24;
a72 = a73;
label25:
a72 = a72 + 2;
a75 = Z[a72];
if(a75 & 0x80000000)
goto label24;
a76 = Z[a75 + 4];
a77 = Z[a75 + 6];
if(a76 == 0x00200119)
goto label25;
label26:
a76 = a76 + 2;
a77 = a77 + 2;
if(Z[a76] & 0x80000000)
goto label25;
a78 = (Z[a76]) - 2;
a81 = Z[a78 + 2];
a80 = Z[a81 + 6];
a84 = Z[a75 + 2];
if(sravn(Z[6 + a84],a80) == 1)
goto label26;
a85 = 2 * (chisli(a80));
a83 = novrebro(a2,a71,Z[a2 + a85],0x0020045B);
if(a83 == 0)
goto label26;
goto label26;
label23:
if(a23 != 5)
goto label5;
ishv(a1);
if(isi == 0x00200105)
goto label27;
opr(*(vdannie + 1),a2);
goto label28;
label27:
*(vdannie + 1) = a2;
label28:
ist = 1;
return;
label5:
if(a22 != 1)
goto label29;
a22 = 0;
a23 = 1;
goto label3;
label29:
if(5 <= a23)
goto label30;
a23 ++;
goto label3;
label30:
ist = 0;
return;
}
void(*inter2[])()={plusmatr,
dostij,
Dostij,
silbnkomp,
grafkondens,
pustpust
}; 