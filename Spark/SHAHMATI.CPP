 #include <windows.h>
 extern char *RS,*C;
 extern UINT *LN,*R,*Z,*SK,*F,*st,ist,dpusthod;
 extern UINT mem(UINT);
 extern UINT text1(UINT*);
 extern UINT convchisl(UINT);
 extern UINT losint(INT);
 extern UINT loschisl(UINT);
 extern void opr(UINT,UINT);
 extern int intchisl(UINT);

 UINT ataki(UINT a, UINT b1, UINT b2, UINT c, UINT d,
            UINT u)
  // a - shahm. pozicija; b1,b2 - koordinati polja
  // figuri; c - cvet figuri. Esli u = 0, to v massive R
  // nachinaja s d sozdajetsja spisok naborov
  // (A1 A2 A3 A4 A5), gde (A1,A2) - pole figuri,
  // atakujushej b1,b2; (A3,A4) - pole, kuda ona delaet
  // hod; A5 - smeshenie v Z terma, predstavljajushego
  // atakujushuju figuru. Vozvrashaet smeshenie pervoj
  // svobodnoj jachejki v R. Pri sostavlenii spiska ne
  // blokirujtsja hodi, podstavljaujushie svoego korolja
  // pod udar. A1,A2,A3,A4 - v formate smeshenij v spiskah.
  // Esli u = 1, to prosto proverjaetsja nalichie figuri,
  // atakujushej b1,b2. Esli ona est, vozvrashaet 1, inache
  // vozvrashaet d.

 {UINT e,s,r,t;
  int i,j,k,m,p,q;
  e = Z[a+2]; // e - matrica pozicii
  i = b1 - 0x00200104; i <<= 1; // i,j - smeshenija
  j = b2 - 0x00200104; j <<= 1; //v nabore stolbcov
                               // i v stolbce polja b1,b2.
  p = Z[e+i]; // p - tek.stroka
  for(k = -2; k <= 2; k += 4)
   {q = 0; s = j;
    while(q == 0)          // cicle prosmotra stroki
     {s += k;              // i poiska ladji ili ferzja
      if(s == 0 || s == 18)
       {q = 1;}
      else
       {r = Z[p+s];
        if(r != 0x00200104)
         {q = 1;
          if(Z[r+4] != c)
           {t = Z[r+2];
            if(t == 0x00200A51 || t == 0x00200A4F)
             {if(u == 1)return 1;
              R[d] = i; R[d+1] = s; R[d+2] = i;
              R[d+3] = j; R[d+4] = r; d += 5;
             }
           }
         }
       }
     }
   }
  for(k = -2; k <= 2; k += 4)
   {q = 0; s = i;
    while(q == 0)          // cicle prosmotra stolbca
     {s += k;              // i poiska ladji ili ferzja
      if(s == 0 || s == 18)
       {q = 1;}
      else
       {p = Z[e+s];
        r = Z[p+j];
        if(r != 0x00200104)
         {q = 1;
          if(Z[r+4] != c)
           {t = Z[r+2];
            if(t == 0x00200A51 || t == 0x00200A4F)
             {if(u == 1)return 1;
              R[d] = s; R[d+1] = j; R[d+2] = i;
              R[d+3] = j; R[d+4] = r; d += 5;
             }
           }
         }
       }
     }
   }
  for(k = -2; k <= 2; k += 4)  // k - goriz. shag
   {for(m = -2; m <= 2; m += 4) // m - vertik.shag
     {q = 0; p = i; s = j;
      while(q == 0)
       {p += k; s += m;
        if(p == 0 || s == 0 || p == 18 || s == 18)
         {q = 1;}
        else
         {r = Z[e+p];         // cicle prosmotra diagonalej
          r = Z[r+s];         // dlja poiska slona ili
          if(r != 0x00200104) // ferzja
           {q = 1;
             if(Z[r+4] != c)
              {t = Z[r+2];
               if(t == 0x00200A51 || t == 0x00200A4E)
                {if(u == 1)return 1;
                 R[d] = p; R[d+1] = s; R[d+2] = i;
                 R[d+3] = j; R[d+4] = r; d += 5;
                }
              }
           }
         }
       }
     }
   }
  for(k = -2; k <= 2; k += 4)  // hod konja - vertik. shag
   {p = i + k;                 // bolshe
    if(p != 0 && p < 18)
     {for(m = -4; m <= 4; m += 8)
	   {q = j + m;
        if(q > 0 && q < 18)
         {r = Z[e+p]; r = Z[r+q];
          if(r != 0x00200104 && Z[r+4] != c && Z[r+2] ==
             0x00200A50)
           {if(u == 1) return 1;
            R[d] = p; R[d+1] = q; R[d+2] = i;
            R[d+3] = j; R[d+4] = r; d += 5;
           }
         }
       }
     }
   }
  for(k = -4; k <= 4; k += 8)  // hod konja - vertik. shag
   {p = i + k;                 // menshe
    if(p > 0 && p < 18)
     {for(m = -2; m <= 2; m += 4)
       {q = j + m;
        if(q != 0 && q < 18)
         {r = Z[e+p]; r = Z[r+q];
          if(r != 0x00200104 && Z[r+4] != c && Z[r+2] ==
             0x00200A50)
           {if(u == 1) return 1;
            R[d] = p; R[d+1] = q; R[d+2] = i;
            R[d+3] = j; R[d+4] = r; d += 5;
           }
         }
       }
     }
   }
  for(k = -2; k <= 2; k += 4)  //peshka - obshij sluchaj
   {p = i+k;
    if(p != 0 && p < 18)
     {q = (c == 0x00200104? j+2 : j-2);
      if(q != 0 && q < 18)
       {r = Z[e+p]; r = Z[r+q];
        if(r != 0x00200104 && Z[r+4] != c && Z[r+2] ==
           0x00200A4D)
         {if(u == 1) return 1;
          R[d] = p; R[d+1] = q; R[d+2] = i;
          R[d+3] = j; R[d+4] = r; d += 5;
         }
       }
     }
   }
               // peshka na prohode
  m = Z[a+4]; // m - predidushij hod;
  if(m != 0)
   {t = Z[m+4];
    if(Z[t+2] == b1 && Z[t+4] == b2)
     {m = Z[m+2]; // m - otkuda bil predidushij hod
      t = Z[e+i]; t = Z[t+j];
      if(t != 0x00200104 && Z[t+2] == 0x00200A4D)
       {t = Z[m+4]; s = (t < b2 ? b2 - t :
        t - b2);
        if(s == 2)
         {for(k = -2; k <= 2; k += 4)
           {p = i+k;
            if(p != 0 && p < 18)
             {r = Z[e+p]; r = Z[r+j];
              if(r != 0 && Z[r+4] != c && Z[r+2] ==
                 0x00200A4D)
               {if(u == 1) return 1;
                s = (c == 0x00200104 ? j-2: j+2);
                R[d] = p; R[d+1] = j; R[d+2] = i;
                R[d+3] = s; R[d+4] = r; d += 5;
               }
             }
           }
         }
       }
     }
   }
  for(k = -2; k <= 2; k += 2)  // hod korolja
   {p = i + k;
    if(p != 0 && p < 18)
     {for(m = -2; m <= 2; m += 2)
       {q = j + m;
        if(q != 0 && q < 18 && (k != 0 || m != 0))
         {r = Z[e+p]; r = Z[r+q];
          if(r != 0x00200104 && Z[r+4] != c && Z[r+2] ==
             0x00200A52)
           {if(u == 1) return 1;
            R[d] = p; R[d+1] = q; R[d+2] = i;
            R[d+3] = j; R[d+4] = r; d += 5;
           }
         }
       }
     }
   }
  return d;
 }

 UINT svjazka(UINT a, UINT b, UINT c, UINT d, UINT e)

 // a - shahm. pozicija; b,c - koordinati polja 1-j
 // figuri; d,e - koordinati polja 2-j
 // figuri. Esli 2-ja figura zagoragivaet 1-ju ot ataki
 // tretjej figuroj, to v pervie dve jachejki massiva F
 // peresilajutsja koordinati polja tretjej figuri i
 // vozvrashaetsja 1. Inache vozvrashaetsja 0.
 // Polja predstavleni v formate smeshenij.

 {UINT f,i,j,p,q,u;
  f = Z[a+2]; // matrica pozicii
  i = 0; j = 0;  // zagotovka napr. vektora
  p = Z[f+b]; p = Z[p+c];
  u = Z[p+4]; // u - cvet pervoj figuri
  if(b == d)
   {j = (e > c ? 2 : -2);}
  else
   {if(c == e)
     {i = (b > d ? -2 : 2);}
    else
     {p = d - b; q = e - c;
      if(p == q || (p+q) == 0)
       {i = (p < 100 ? 2 : -2);
        j = (q < 100 ? 2 : -2);
       }
     }
   }
  if(i != 0 || j != 0)
   {b += i; c += j;
    while(b != d || c != e)
	 {q = Z[f+b];q = Z[q+c];
	  if(q != 0x00200104)
	   {return 0;
	   }
	  b += i; c += j;
	 }
	p = 0;
    while(p == 0)
     {d += i; e += j;
      if(d == 0 || e == 0 || d == 18 || e == 18)
       {p = 1;}
      else
       {q = Z[f+d]; q = Z[q+e];
        if(q != 0x00200104)
         {p = 1;
          if(Z[q+4] != u)
           {q = Z[q+2];
            if(q == 0x00200A51 || (q == 0x00200A4F &&
               (i == 0 || j == 0)) || (q == 0x00200A4E &&
                i != 0 && j != 0))
             {F[0] = d; F[1] = e;
              return 1;
             }
           }
         }
       }
     }
   }
  return 0;
 }

 void smkorol(UINT a, UINT b) // a - shahmatnaja pozicija;
       //b - cvet figur. V pervie dve jachejki massiva F
       // zanosjatsja koordinati polja korolja cveta b.
       // format koordinat - smeshenija.

 {UINT e,i,j,p,q;
  F[0] = 0;
  e = Z[a+2];
  for(i = 2; i < 18; i += 2)
   {p = Z[e+i];
    for(j = 2; j < 18; j += 2)
     {q = Z[p+j];
      if(q != 0x00200104 && Z[q+2] == 0x00200A52 &&
         Z[q+4] == b)
       {F[0] = i; F[1] = j;
        return;
       }
     }
   }
 }

 UINT oprhod(UINT a, UINT b, UINT c)
  // a - shahm. pozicija; b - pole, s kotorogo
  // delaetsja hod; c - pole, kuda delaetsja
  // hod. Vozvrashaet smeshenie v Z novoj shahmatnoj
  // pozicii, voznikajushej posle hoda. Pri nehvatke
  // mesta vozvrashaet 0.

  {UINT f,i,j,k,m,n,*p,q,r,s,*t,u;

   *st = a; st++;
   *st = b; st++;
   *st = c; st++;
   p = st;
   for(i = 1, j = 2; i <= 8; i++,j+= 2)
    {q = mem(20);
     if(q == 0)return 0;
     a = *(p-3);
     f = Z[a+2];
     for(k = 1, m = q+2, n = Z[f+j]+2; k <= 8; k++,
         m += 2, n += 2)
      {Z[m] = Z[n]; Z[m+1] = 0;
      }
     *st = q; st++;
    }
   q = text1(p);  // v steke viragenij po smesheniju p
   *st = q; st++; // sohranena ssilka na kopiju matrici
   q = mem(8);
   if(q == 0)return 0;
   Z[q+2] = *(p-2); Z[q+3] = 0;
   Z[q+4] = *(p-1); Z[q+5] = 0;
   *st = q; st++; // zapisali hod
   t = st;
   for(i = 2; i <= 4; i += 2) // kopirovanie
    {q = mem(8);              // ukazatelja vozmognosti
     if(q == 0)return 0;      // rokirovki
     a = *(p-3);
     b = Z[a+6]; b = Z[b+i];
     for(j = 2; j <= 5; j++)
      {Z[q+j] = Z[b+j];}
     *st = q; st++;
    }
   q = text1(t);
   *st = q; st++;
   a = *p; b = *(p-2); c = *(p-1);
   i = Z[b+2]; i -= 0x00200104; i <<= 1; // i, j - otkuda
   j = Z[b+4]; j -= 0x00200104; j <<= 1; // delaem hod
   r = Z[c+2]; k = r - 0x00200104; k <<= 1; //k, m - kuda
   s = Z[c+4]; m = s - 0x00200104; m <<= 1; // delaem hod
   q = Z[a+i]; f = Z[q+j]; // f - figura
   Z[q+j] = 0x00200104; // figura ushla s polja
   n = Z[f+2]; // tip figuri
   u = Z[f+4]; // cvet figuri
   q = mem(14); // novij term dlja figuri
   if(q == 0)return 0;
   Z[q+2] = ((n == 0x00200A4D && (m == 2 || m == 16)) ?
              0x00200A51 : n);
   Z[q+3] = 0x0003000A;
   Z[q+4] = u;
   Z[q+5] = 0x00020002;
   Z[q+6] = 0x002000BA;
   Z[q+7] = 0x00040006;
   Z[q+8] = r;
   Z[q+9] = 0x00020002;
   Z[q+10] = s;
   Z[q+11] = 0x00040002;
   a = *p;
   r = Z[a+k]; Z[r+m] = q; // pomestili figuru na novoe
                             // mesto
   if(n == 0x00200A4D && i != k) // peshka na prohode
    {a = *(p-3); b = *p; q = Z[a+4];  // a - staraja poz.
     if(q != 0x00200104)   // b - novaja poz.
      {r = Z[q+2]; // otkuda sdelan predid.hod
       q = Z[q+4]; // kuda sdelan predid.hod
       c = Z[q+2]; c -= 0x00200104; c <<= 1;
       a = Z[b+c];
       c = Z[q+4]; c -= 0x00200104; c <<= 1;
       s = Z[a+c]; // figura predidushego hoda
       if(Z[s+2] == 0x00200A4D && Z[r+2] == Z[q+2])
        {c = Z[r+4]-Z[q+4];
         if(c == 2 || c == -2)
          {c = Z[b+k]; c = Z[c+m];
           if(c == 0x00200104)
            {Z[a+c] = 0x00200104; // snjatie peshki
            }
          }
        }

      }
    }
   if(n == 0x00200A52 && (i > k+2 || k > i+2)) //rokirovka
    {if(k < 10)
      {r = 2; s = 8;}
     else
      {r = 16; s = 12;}
     b = Z[a+r]; Z[b+j] = 0;  // ladjia ushla
     q = mem(14); // novij term dlja ladji
     if(q == 0)return 0;
     Z[q+2] = 0x00200A4F;
     Z[q+3] = 0x0003000A;
     Z[q+4] = u;
     Z[q+5] = 0x00200002;
     Z[q+6] = 0x002000BA;
     Z[q+7] = 0x00040006;
     Z[q+8] = s;
     Z[q+9] = 0x00020002;
     b = *(p-2);
     Z[q+10] = Z[b+2];
     Z[q+11] = 0x00040002;
     a = *p;
     r = Z[a+s]; Z[r+j] = q; // pomestili ladju
    }
   q = *(st-1);
   if(u == 0x00200104)
    {q = Z[q+2];}
   else
    {q = Z[q+4];}
   if(n == 0x00200A52)
    {Z[q+2] = 0x00200105; Z[q+4] = 0x00200105;}
   else
    {if(n == 0x00200A4F)
      {if(u == 0x00200104 && j == 2)
        {if(i == 2)
          {Z[q+2] = 0x00200105;}
         else
          {if(i == 16)
            {Z[q+4] = 0x00200105;}
          }
        }
       if(u == 0x00200105 && j == 16)
        {if(i == 2)
          {Z[q+2] = 0x00200105;}
         else
          {if(i == 16)
            {Z[q+4] = 0x00200105;}
          }
        }
      }
    }
   q = text1(p);  // sborka trojki pozicii
   st -= 3;
   return q;
  }

 UINT razdeljaet(UINT a, UINT b, UINT c, UINT d, UINT e,
                 UINT f) // (a,b); (c,d); (e,f) -
            // koordinati polej na shahmatnoj doske.
            // Esli (c,d) raspologeno megdu (a,b) i (e,f),
            // to vozvrashaen 1, inache - 0.
 {UINT p,q,r,s;
  if(a == e)
   {if(c == a && ((b < d && d < f)||(f < d && d < b)))
     return 1;
   }
  else
   {if(b == f)
     {if(d == b && ((a < c && c < e)||(e < c && c < a)))
       return 1;
     }
    else
     {p = (a < e ? e - a : a - e);
      q = (b < f ? f - b : b - f);
      r = (a < c ? c - a : a - c);
      s = (b < d ? d - b : b - d);
      if(p == q && r == s &&
          ((a < c && c < e)||(e < c && c < a))&&
          ((b < d && d < f)||(f < d && d < b))
        )
       return 1;
     }
   }
  return 0;
 }

 UINT dopusthod(UINT a, UINT b, UINT c, UINT d, UINT e,
                 UINT f)
   // a - shahm. pozicija; b,c - koordinati polja figuri,
   // delajushej hod; d,e - koordinati polja, kuda ona
   // delaet hod. f - smeshenie pervoj svobodnoj jachejki
   // v R. Esli hod ne stavit svoego korolja pod
   // udar i ne ignoriruet shaha, to vozvrashaet 0,
   // inache - 1. b,c,d,e - v formate smeshenij.

 {UINT f1,g,h,p,q,r,s,t,m;
  if(dpusthod == 1)
   {return 0;}
  f1 = Z[a+2]; // f1 - matrica pozicii;
  g = Z[f1+b]; g = Z[g+c]; g = Z[g+4]; // g - cvet figuri
  smkorol(a,g);
  if(F[0] == 0)
   {return 1;}
  p = F[0]; q = F[1];
  h = svjazka(a,p,q,b,c);
  if(h == 1 && (F[0] != d || F[1] != e))
   {m = razdeljaet(p,q,d,e,F[0],F[1]);
    if(m == 0) return 1;
   }
  r = (p >> 1); r += 0x00200104;
  s = (q >> 1); s += 0x00200104;
  t = ataki(a,r,s,g,f,0);
  while(f < t)
   {if(d != R[f] || e != R[f+1])
     {r = R[f+4]; r = Z[r+2];
      if(r == 0x00200A4D || r == 0x00200A50)
       {return 1;}
      else
       {m = razdeljaet(p,q,d,e,R[f],R[f+1]);
        if(m == 0)
         {return 1;}
       }
     }
    f += 5;
   }
  return 0;
 }

 void smataka(UINT *a)  // operator "shahmblok(
                        // smataka...)"

 {UINT b,c,d,e,m,n,k,h,f,g,i,j,*p,q,*r,s,u,v;

  b = *(a+1); c = *(a+2); // b - shahm.pozicia; c- pole;
  d = *(a+3);             // d - cvet figuri
  e = (d < 0x00200106 ? d : d - 2);
  m = ataki(b,Z[c+2],Z[c+4],e,0,0);
  f = Z[b+2]; // f - matrica pozicii
  i = Z[c+2]; i -= 0x00200104; i <<= 1; // i,j - smeshenija
  j = Z[c+4]; j -= 0x00200104; j <<= 1; // dlja polja c
  g = Z[f+i]; g = Z[g+j]; g = Z[g+2]; // tip figuri
  p = st;
  n = 0; // smeshenie v R tekushej pjaterki
  while(n < m)
   {k = 0; // indikator nedopustimogo hoda
    r = st;
    if(g != 0x00200A52)
     {h = R[n+4]; h = Z[h+2]; // h - tip atakujushej
                              // figuri
      if(h != 0x00200A52)
       {k = dopusthod(b,R[n],R[n+1],R[n+2],R[n+3],m);
       }
      else
       {if(d < 0x00200106)
         {q = mem(8);
          if(q == 0)return;
          Z[q+2] = ((R[n]>>1)+0x00200104); Z[q+3] = 0;
          Z[q+4] = ((R[n+1]>>1)+0x00200104); Z[q+5] = 0;
          *st = q; st++;
          q = mem(8);
          if(q == 0)return;
          u = ((R[n+2]>>1)+0x00200104);
          v = ((R[n+3]>>1)+0x00200104);
          Z[q+2] = u; Z[q+3] = 0;
          Z[q+4] = v; Z[q+5] = 0;
          *st = q; st++;
          h = oprhod(b,*(st-2),*(st-1));
          st = r;
          s = (e == 0x00200104 ? 0x00200105 : 0x00200104);
          k = ataki(h,u,v,s,0,1);
         }
       }
     }
    if(k == 0)
     {if(r == st)
       {q = mem(8);
        if(q == 0)return;
        Z[q+2] = ((R[n]>>1)+0x00200104); Z[q+3] = 0;
        Z[q+4] = ((R[n+1]>>1)+0x00200104); Z[q+5] = 0;
        *st = q; st++;
        q = mem(8);
        if(q == 0)return;
        u = ((R[n+2]>>1)+0x00200104);
        v = ((R[n+3]>>1)+0x00200104);
        Z[q+2] = u; Z[q+3] = 0;
        Z[q+4] = v; Z[q+5] = 0;
        *st = q; st++;
       }
      *st = R[n+4]; st++;
      q = text1(r);
      *st = q;
      st++;
     }
    n += 5;
   }
  q = text1(p);
  opr(*(a+4),q);
 }

 void smhod(UINT*a) // operator "shahmblok(smhod...)"

 {UINT b,c,d,e,f,g,p,q,r,*s,*t,m,n1,n2;
  int i,j,h1,h2,k1,k2,m1,m2;

  b = *(a+1); c = *(a+2); // b - shahm.pozicia; c- pole;
  d = Z[b+2]; // d - matrica pozicii
  i = (int)(Z[c+2] - 0x00200104); i <<= 1; // i,j - smeshenija
  j = (int)(Z[c+4] - 0x00200104); j <<= 1; // polja
  e = Z[d+i]; e = Z[e+j]; // e - figura polja
         // v R sozdajetsja spisok pjaterok (A1 A2 A3 A4 A5),
         // gde (A1,A2) - pole figuri, kuda delaetsja hod;
         // A3 - libo 0, libo smeshenie v Z terma,
         // predstavljajushego figuru, vzjatuju pri hode.
         // V poslednem sluchae (A4,A5) - pole, gde nahodilas
         // vzjataja figura.
  p = 0; // p - pervaja jachejka v R posle spiska pjaterok
  if(e != 0x00200104)
   {f = Z[e+2]; // f - tip figuri;
    g = Z[e+4]; // g - cvet figuri;
	if(f == 0x00200A4F || f == 0x00200A51) // ladja ili ferz
	 {for(k1 = 0; k1 < 2; k1++) // k1 - ukazatel stroki (0)
                                // libo stolbca (1)
	   {for(k2 = -2; k2 <= 2; k2 += 4) // k2 - smeshenie
	     {if(k1 == 0)
	       {h1 = 0; h2 = k2;}
		  else
		   {h1 = k2; h2 = 0;}
	      m1 = i; m2 = j; // tekushie smeshenija
          e = 0; // indikator konca cicla
          while(e == 0)
		   {m1 += h1; m2 += h2;
	        if(m1 == 0 || m1 == 18 || m2 == 0 || m2 == 18)
			 {e = 1;}
			else
			 {m = Z[d+m1]; m = Z[m+m2]; // m - sodergimoe polja
			  if(m == 0x00200104)
			   {r = dopusthod(b,i,j,m1,m2,p);
			    if(r == 0)
				 {R[p] = m1; R[p+1] = m2;
				  R[p+2] = 0;
				  p += 5;
				 }
			   }
			  else
			   {e = 1;
			    if(Z[m+4] != g)
				 {r = dopusthod(b,i,j,m1,m2,p);
			      if(r == 0)
				   {R[p] = m1; R[p+1] = m2;
				    R[p+2] = m; R[p+3] = m1;
					R[p+4] = m2;
				    p += 5;
				   }
				 }
			   }
			 }
		   }
	     }
	   }
	 }
    if(f == 0x00200A4E || f == 0x00200A51) // slon ili ferz
	 {for(h1 = -2; h1 <= 2; h1 += 4) // h1 - vertik.shag
	   {for(h2 = -2; h2 <= 2; h2 += 4) // h2 - goriz.shag
	     {m1 = i; m2 = j; // tekushie smeshenija
          e = 0; // indikator konca cicla
          while(e == 0)
		   {m1 += h1; m2 += h2;
	        if(m1 == 0 || m1 == 18 || m2 == 0 || m2 == 18)
			 {e = 1;}
			else
			 {m = Z[d+m1]; m = Z[m+m2]; // m - sodergimoe polja
			  if(m == 0x00200104)
			   {r = dopusthod(b,i,j,m1,m2,p);
			    if(r == 0)
				 {R[p] = m1; R[p+1] = m2;
				  R[p+2] = 0;
				  p += 5;
				 }
			   }
			  else
			   {e = 1;
			    if(Z[m+4] != g)
				 {r = dopusthod(b,i,j,m1,m2,p);
			      if(r == 0)
				   {R[p] = m1; R[p+1] = m2;
				    R[p+2] = m; R[p+3] = m1;
					R[p+4] = m2;
				    p += 5;
				   }
				 }
			   }
			 }
		   }
	     }
	   }
	 }
    if(f == 0x00200A50) // konb
	 {for(h1 = -2; h1 <= 2; h1 += 4)// hod konja - vertik. shag
       {m1 = i + h1;                // bolshe
        if(m1 != 0 && m1 < 18)
         {for(h2 = -4; h2 <= 4; h2 += 8)
	       {m2 = j + h2;
            if(m2 > 0 && m2 < 18)
             {m = Z[d+m1]; m = Z[m+m2];
              if(m == 0x00200104)
			   {r = dopusthod(b,i,j,m1,m2,p);
			    if(r == 0)
				 {R[p] = m1; R[p+1] = m2;
				  R[p+2] = 0;
				  p += 5;
				 }
			   }
			  else
			   {if(Z[m+4] != g)
				 {r = dopusthod(b,i,j,m1,m2,p);
			      if(r == 0)
				   {R[p] = m1; R[p+1] = m2;
				    R[p+2] = m; R[p+3] = m1;
					R[p+4] = m2;
				    p += 5;
				   }
				 }
			   }
			 }
           }
         }
       }
      for(h1 = -4; h1 <= 4; h1 += 8) // hod konja - vertik. shag
       {m1 = i + h1;                 // menshe
        if(m1 > 0 && m1 < 18)
         {for(h2 = -2; h2 <= 2; h2 += 4)
           {m2 = j + h2;
            if(m2 != 0 && m2 < 18)
             {m = Z[d+m1]; m = Z[m+m2];
              if(m == 0x00200104)
			   {r = dopusthod(b,i,j,m1,m2,p);
			    if(r == 0)
				 {R[p] = m1; R[p+1] = m2;
				  R[p+2] = 0;
				  p += 5;
				 }
			   }
			  else
			   {if(Z[m+4] != g)
				 {r = dopusthod(b,i,j,m1,m2,p);
			      if(r == 0)
				   {R[p] = m1; R[p+1] = m2;
				    R[p+2] = m; R[p+3] = m1;
					R[p+4] = m2;
				    p += 5;
				   }
				 }
			   }
			 }
           }
         }
       }
     }
	if(f == 0x00200A52) // korol
	 {q = mem(8);
      if(q == 0)return;
      Z[q+2] = 0x00200104; Z[q+3] = 0;
      Z[q+4] = 0x00200104; Z[q+5] = 0;
      *st = q; st++;
      for(h1 = -2; h1 <= 2; h1 += 2)  // hod korolja
       {m1 = i + h1;
        if(m1 != 0 && m1 < 18)
         {for(h2 = -2; h2 <= 2; h2 += 2)
           {m2 = j + h2;
            if(m2 != 0 && m2 < 18 && (h1 != 0 || h2 != 0))
             {m = Z[d+m1]; m = Z[m+m2];
			  if(m == 0x00200104)
			   {q = *(st-1);
			    Z[q+2] = (m1 >> 1)+0x00200104;
				Z[q+4] = (m2 >> 1)+0x00200104;
				r = oprhod(b,c,q);
				r = ataki(r,Z[q+2],Z[q+4],g,0,1);
				if(r == 0)
				 {R[p] = m1; R[p+1] = m2;
				  R[p+2] = 0;
				  p += 5;
				 }
               }
			  else
			   {if(Z[m+4] != g)
			     {q = *(st-1);
			      Z[q+2] = (m1 >> 1)+0x00200104;
				  Z[q+4] = (m2 >> 1)+0x00200104;
				  r = oprhod(b,c,q);
				  r = ataki(r,Z[q+2],Z[q+4],g,0,1);
				  if(r == 0)
                   {R[p] = m1; R[p+1] = m2;
				    R[p+2] = m; R[p+3] = m1;
					R[p+4] = m2;
				    p += 5;
				   }
				 }
			   }
			 }
		   }
		 }
	   }
	  st--;
	 }
	if(f == 0x00200A4D) // peshka
     { // snachala - prjamoj hod peshki
	  m1 = Z[d+i]; // tek. stolbec
	  for(k1 = 2; k1 <= 4; k1 += 2) // k1 - dlina hoda
	   {h1 = 0;
		if(g == 0x00200104)
	     {if(k1 == 2 || (j == 4 && Z[m1+6] == 0x00200104))
		   {h1 = j+k1;}
	     }
		else
		 {if(k1 == 2 || (j == 14 && Z[m1+12] == 0x00200104))
		   {h1 = j-k1;}
		 }
		if(h1 != 0 && h1 < 18)
		 {m = Z[m1+h1];
          if(m == 0x00200104)
		   {r = dopusthod(b,i,j,i,h1,p);
			if(r == 0)
			 {R[p] = i; R[p+1] = h1;
			  R[p+2] = 0;
			  p += 5;
			 }
		   }

		 }
	   }
	    // teper - hod peshkoj so vzjatiem
	  for(k1 = -2; k1 <= 4; k1 += 4) // k1 - goriz. smeshenie
	   {h1 = i+k1;
	    if(h1 != 0 && h1 < 18)
		 {m1 = Z[d+h1]; // stolbec vzjatija
		  h2 = (g == 0x00200104 ? j+2 : j-2);
          if(h2 != 0 && h2 < 18)
		   {m = Z[m1+h2];
		    if(m != 0x00200104) // obichnoe vzjatie
			 {if(Z[m+4] != g)
     		   {r = dopusthod(b,i,j,h1,h2,p);
			    if(r == 0)
			     {R[p] = h1; R[p+1] = h2;
			      R[p+2] = m; R[p+3] = h1;
				  R[p+4] = h2;
			      p += 5;
			     }
			   }
			 }
			else   // vzjatie na prohode
			 {m2 = Z[b+4]; // predidushij hod
			  r = Z[m2+2]; // otkuda bil hod
			  if(m2 != 0x00200104)
			   {q = Z[m2+4]; // pole, kuda bil hod
			    n1 = Z[q+2]; n1 -= 0x00200104; n1 <<= 1;
				n2 = Z[q+4]; n2 -= 0x00200104; n2 <<= 1;
				  // n1,n2 - smeshenija predid. hoda
				e = 0; // indikator vzjatija;
				if(n1 == h1)
				 {if(g == 0x00200104)
				   {if(n2 == 10 && j == 10 &&
				        Z[r+4] == 0x0020010B)
				     {e = 1;}
				   }
				  else
				   {if(n2 == 8 && j == 8 &&
				        Z[r+4] == 0x00200106)
				     {e = 1;}
				   }
                 }
                if(e == 1)
				 {m = Z[m1+n2];
				  if(Z[m+2] == 0x00200A4D && Z[m+4] != g)
         		   {r = dopusthod(b,i,j,h1,h2,p);
			        if(r == 0)
			         {R[p] = h1; R[p+1] = h2;
			          R[p+2] = m; R[p+3] = n1;
				      R[p+4] = n2;
			          p += 5;
			         }
			       }
				 }
			   }
			 }
		   }
		 }
	   }
	 }
   }
  s = st;
  q = 0;
  while(q < p)
   {t = st;
    m = mem(8);
    if(m == 0)return;
    Z[m+2] = ((R[q]>>1)+0x00200104); Z[m+3] = 0;
    Z[m+4] = ((R[q+1]>>1)+0x00200104); Z[m+5] = 0;
    *st = m; st++;
    if(R[q+2] != 0)
	 {m = mem(8);
      if(m == 0)return;
      Z[m+2] = ((R[q+3]>>1)+0x00200104); Z[m+3] = 0;
      Z[m+4] = ((R[q+4]>>1)+0x00200104); Z[m+5] = 0;
      *st = m; st++;
	  *st = R[q+2]; st++;
	 }
	else
	 {*st = 0x00200104; st++;
	  *st = 0x00200104; st++;
	 }
    m = text1(t);
	*st = m; st++;
	q += 5;
   }
  q = text1(s);
  opr(*(a+3),q);
 }
 void smHod(UINT*a) // operator "shahmblok(smHod...)"

 {UINT b,c,d,e,f,g,p,q,r,*s,*t,m,n1,n2;
  int i,j,h1,h2,k1,k2,m1,m2;

  b = *(a+1); c = *(a+2); // b - shahm.pozicia; c- pole;
  d = Z[b+2]; // d - matrica pozicii
  i = (int)(Z[c+2] - 0x00200104); i <<= 1; // i,j - smeshenija
  j = (int)(Z[c+4] - 0x00200104); j <<= 1; // polja
  e = Z[d+i]; e = Z[e+j]; // e - figura polja
         // v R sozdajetsja spisok pjaterok (A1 A2 A3 A4 A5),
         // gde (A1,A2) - pole figuri, kuda delaetsja hod;
         // A3 - libo 0, libo smeshenie v Z terma,
         // predstavljajushego figuru, vzjatuju pri hode.
         // V poslednem sluchae (A4,A5) - pole, gde nahodilas
         // vzjataja figura.
  p = 0; // p - pervaja jachejka v R posle spiska pjaterok
  if(e != 0x00200104)
   {f = Z[e+2]; // f - tip figuri;
    g = Z[e+4]; // g - cvet figuri;
	if(f == 0x00200A4F || f == 0x00200A51) // ladja ili ferz
	 {for(k1 = 0; k1 < 2; k1++) // k1 - ukazatel stroki (0)
                                // libo stolbca (1)
	   {for(k2 = -2; k2 <= 2; k2 += 4) // k2 - smeshenie
	     {if(k1 == 0)
	       {h1 = 0; h2 = k2;}
		  else
		   {h1 = k2; h2 = 0;}
	      m1 = i; m2 = j; // tekushie smeshenija
          e = 0; // indikator konca cicla
          while(e == 0)
		   {m1 += h1; m2 += h2;
	        if(m1 == 0 || m1 == 18 || m2 == 0 || m2 == 18)
			 {e = 1;}
			else
			 {m = Z[d+m1]; m = Z[m+m2]; // m - sodergimoe polja
			  if(m == 0x00200104)
			   {R[p] = m1; R[p+1] = m2;
				  R[p+2] = 0;
				  p += 5;
			   }
			  else
			   {e = 1;
			    if(Z[m+4] != g)
				 {R[p] = m1; R[p+1] = m2;
				    R[p+2] = m; R[p+3] = m1;
					R[p+4] = m2;
				    p += 5;
				 }
			   }
			 }
		   }
	     }
	   }
	 }
    if(f == 0x00200A4E || f == 0x00200A51) // slon ili ferz
	 {for(h1 = -2; h1 <= 2; h1 += 4) // h1 - vertik.shag
	   {for(h2 = -2; h2 <= 2; h2 += 4) // h2 - goriz.shag
	     {m1 = i; m2 = j; // tekushie smeshenija
          e = 0; // indikator konca cicla
          while(e == 0)
		   {m1 += h1; m2 += h2;
	        if(m1 == 0 || m1 == 18 || m2 == 0 || m2 == 18)
			 {e = 1;}
			else
			 {m = Z[d+m1]; m = Z[m+m2]; // m - sodergimoe polja
			  if(m == 0x00200104)
			   {R[p] = m1; R[p+1] = m2;
				  R[p+2] = 0;
				  p += 5;
			   }
			  else
			   {e = 1;
			    if(Z[m+4] != g)
				 {R[p] = m1; R[p+1] = m2;
				    R[p+2] = m; R[p+3] = m1;
					R[p+4] = m2;
				    p += 5;
				 }
			   }
			 }
		   }
	     }
	   }
	 }
    if(f == 0x00200A50) // konb
	 {for(h1 = -2; h1 <= 2; h1 += 4)// hod konja - vertik. shag
       {m1 = i + h1;                // bolshe
        if(m1 != 0 && m1 < 18)
         {for(h2 = -4; h2 <= 4; h2 += 8)
	       {m2 = j + h2;
            if(m2 > 0 && m2 < 18)
             {m = Z[d+m1]; m = Z[m+m2];
              if(m == 0x00200104)
			   {R[p] = m1; R[p+1] = m2;
				  R[p+2] = 0;
				  p += 5;
			   }
			  else
			   {if(Z[m+4] != g)
				 {R[p] = m1; R[p+1] = m2;
				  R[p+2] = m; R[p+3] = m1;
				  R[p+4] = m2;
				  p += 5;
				 }
			   }
			 }
           }
         }
       }
      for(h1 = -4; h1 <= 4; h1 += 8) // hod konja - vertik. shag
       {m1 = i + h1;                 // menshe
        if(m1 > 0 && m1 < 18)
         {for(h2 = -2; h2 <= 2; h2 += 4)
           {m2 = j + h2;
            if(m2 != 0 && m2 < 18)
             {m = Z[d+m1]; m = Z[m+m2];
              if(m == 0x00200104)
			   {R[p] = m1; R[p+1] = m2;
				R[p+2] = 0;
				p += 5;
			   }
			  else
			   {if(Z[m+4] != g)
				 {R[p] = m1; R[p+1] = m2;
				  R[p+2] = m; R[p+3] = m1;
				  R[p+4] = m2;
				  p += 5;
				 }
			   }
			 }
           }
         }
       }
     }
	if(f == 0x00200A52) // korol
	 {for(h1 = -2; h1 <= 2; h1 += 2)  // hod korolja
       {m1 = i + h1;
        if(m1 != 0 && m1 < 18)
         {for(h2 = -2; h2 <= 2; h2 += 2)
           {m2 = j + h2;
            if(m2 != 0 && m2 < 18 && (h1 != 0 || h2 != 0))
             {m = Z[d+m1]; m = Z[m+m2];
			  if(m == 0x00200104)
			   {R[p] = m1; R[p+1] = m2;
				R[p+2] = 0;
				p += 5;
			   }
			  else
			   {if(Z[m+4] != g)
			     {R[p] = m1; R[p+1] = m2;
				  R[p+2] = m; R[p+3] = m1;
				  R[p+4] = m2;
				  p += 5;
				 }
			   }
			 }
		   }
		 }
	   }
	 }
	if(f == 0x00200A4D) // peshka
     { // snachala - prjamoj hod peshki
	  m1 = Z[d+i]; // tek. stolbec
	  for(k1 = 2; k1 <= 4; k1 += 2) // k1 - dlina hoda
	   {h1 = 0;
		if(g == 0x00200104)
	     {if(k1 == 2 || (j == 4 && Z[m1+6] == 0x00200104))
		   {h1 = j+k1;}
	     }
		else
		 {if(k1 == 2 || (j == 14 && Z[m1+12] == 0x00200104))
		   {h1 = j-k1;}
		 }
		if(h1 != 0 && h1 < 18)
		 {m = Z[m1+h1];
          if(m == 0x00200104)
		   {R[p] = i; R[p+1] = h1;
			R[p+2] = 0;
			p += 5;
	       }

		 }
	   }
	    // teper - hod peshkoj so vzjatiem
	  for(k1 = -2; k1 <= 4; k1 += 4) // k1 - goriz. smeshenie
	   {h1 = i+k1;
	    if(h1 != 0 && h1 < 18)
		 {m1 = Z[d+h1]; // stolbec vzjatija
		  h2 = (g == 0x00200104 ? j+2 : j-2);
          if(h2 != 0 && h2 < 18)
		   {m = Z[m1+h2];
		    if(m != 0x00200104) // obichnoe vzjatie
			 {if(Z[m+4] != g)
     		   {R[p] = h1; R[p+1] = h2;
			    R[p+2] = m; R[p+3] = h1;
				R[p+4] = h2;
			    p += 5;
			   }
			 }
			else   // vzjatie na prohode
			 {m2 = Z[b+4]; // predidushij hod
			  r = Z[m2+2]; // otkuda bil hod
			  if(m2 != 0x00200104)
			   {q = Z[m2+4]; // pole, kuda bil hod
			    n1 = Z[q+2]; n1 -= 0x00200104; n1 <<= 1;
				n2 = Z[q+4]; n2 -= 0x00200104; n2 <<= 1;
				  // n1,n2 - smeshenija predid. hoda
				e = 0; // indikator vzjatija;
				if(n1 == h1)
				 {if(g == 0x00200104)
				   {if(n2 == 10 && j == 10 &&
				        Z[r+4] == 0x0020010B)
				     {e = 1;}
				   }
				  else
				   {if(n2 == 8 && j == 8 &&
				        Z[r+4] == 0x00200106)
				     {e = 1;}
				   }
                 }
                if(e == 1)
				 {m = Z[m1+n2];
				  if(Z[m+2] == 0x00200A4D && Z[m+4] != g)
         		   {R[p] = h1; R[p+1] = h2;
			        R[p+2] = m; R[p+3] = n1;
				    R[p+4] = n2;
			        p += 5;
			       }
				 }
			   }
			 }
		   }
		 }
	   }
	 }
   }
  s = st;
  q = 0;
  while(q < p)
   {t = st;
    m = mem(8);
    if(m == 0)return;
    Z[m+2] = ((R[q]>>1)+0x00200104); Z[m+3] = 0;
    Z[m+4] = ((R[q+1]>>1)+0x00200104); Z[m+5] = 0;
    *st = m; st++;
    if(R[q+2] != 0)
	 {m = mem(8);
      if(m == 0)return;
      Z[m+2] = ((R[q+3]>>1)+0x00200104); Z[m+3] = 0;
      Z[m+4] = ((R[q+4]>>1)+0x00200104); Z[m+5] = 0;
      *st = m; st++;
	  *st = R[q+2]; st++;
	 }
	else
	 {*st = 0x00200104; st++;
	  *st = 0x00200104; st++;
	 }
    m = text1(t);
	*st = m; st++;
	q += 5;
   }
  q = text1(s);
  opr(*(a+3),q);
 }

void smnapadenie(UINT*a) // operator "shahmblok(smnapadenie...)"

 {UINT b,c,d,e,g,i,j,i1,j1,k1,k2,m,m1,m2,p,q,r,r1,*s,*t;
  int f1,f2,h1,h2,n1,n2;
  b = *(a+1); c = *(a+2); // b - shahm.pozicia; c- pole;
  d = Z[b+2]; // d - matrica pozicii
  i = Z[c+2] - 0x00200104; i <<= 1; // i,j - smeshenija
  j = Z[c+4] - 0x00200104; j <<= 1; // polja
  e = Z[d+i]; e = Z[e+j]; // e - figura polja
         // v R sozdajetsja spisok chetverok (A1 A2 A3 A4),
         // gde (A1,A2) - pole figuri, delajushej hod;
         // (A3,A4) - kuda ona delaet hod
  p = 0; // p - pervaja jachejka v R posle spiska chetverok
  if(e != 0x00200104)
   {g = Z[e+4]; // g - cvet figuri;
    for(f1 = -2; f1 <= 2; f1 += 2)
	 {for(f2 = -2; f2 <= 2; f2 += 2)
	   {if(f1 != 0 || f2 != 0)
	     {q = 0; // indikator okonchanija cicla
	      i1 = i; j1 = j; // tek. koord
		  while(q == 0)
		   {i1 += f1; j1 += f2;
		    if(i1 != 0 && i1 < 18 && j1 != 0 && j1 < 18)
			 {m = Z[d+i1]; m = Z[m+j1];
			  if(m != 0x00200104)
			   {q = 1;}
			  if(m == 0x00200104 || Z[m+4] == g)
			   {for(h1 = -2; h1 <= 2; h1 += 2)
			     {for(h2 = -2; h2 <= 2; h2 += 2)
			       {if((h1 != 0 || h2 != 0) && ((f1+h1) != 0 ||
				     (f2+h2) != 0) && (m != 0x00200104 ||
					  f1 != h1 || f2 != h2)
					  )
			         {k1 = i1; k2 = j1;
			          r = 0;
					  while(r == 0)
					  {k1 += h1; k2 += h2;
					    if(k1 != 0 && k2 != 0 && k1 < 18
							&& k2 < 18)
						 {m2 = Z[d+k1]; m2 = Z[m2+k2];
						  if(m2 != 0x00200104)
						   {r = 1;
						    if(Z[m2+4] != g)
							 {m1 = Z[m2+2];
							  if(m1 == 0x00200A51 || // ferz
								 (m1 == 0x00200A4F && // ladja
								 (h1 == 0 || h2 == 0)&&
								 (f1 == 0 || f2 == 0)) ||
                                 (m1 == 0x00200A4E &&  // slon
								  h1 != 0 && h2 != 0 &&
								  f1 != 0 && f2 != 0)
						        )
							   {r1 = dopusthod(b,k1,k2,i1,j1,p);
							    if(r1 == 0)
								 {R[p] = k1;
								  R[p+1] = k2;
								  R[p+2] = i1;
                                  R[p+3] = j1;
								  p += 4;
								 }
							   }
							 }
						   }
					     }
						else
						 {r = 1;}
					   }
			         }
			       }
			     }
			   }
			 }
			else
			 {q = 1;}
		   }
	     }
	   }
	 }
    for(f1 = -2; f1 <= 2; f1 += 4)  // hod konja - vertik. shag
     {i1 = i + f1;                 // bolshe
      if(i1 != 0 && i1 < 18)
       {for(f2 = -4; f2 <= 4; f2 += 8)
	     {j1 = j + f2;
          if(j1 > 0 && j1 < 18)
           {m = Z[d+i1]; m = Z[m+j1];
            if(m == 0x00200104 || Z[m+4] == g)
	     	 {for(h1 = -2; h1 <= 2; h1 += 4)
               {k1 = i1 + h1;
                if(k1 != 0 && k1 < 18)
                 {for(h2 = -4; h2 <= 4; h2 += 8)
	               {k2 = j1 + h2;
                     if(k2 > 0 && k2 < 18)
					  {m2 = Z[d+k1]; m2 = Z[m2+k2];
	                   if(m2 != 0x00200104 &&
						  Z[m2+2] == 0x00200A50 &&
						  Z[m2+4] != g)
					    {r1 = dopusthod(b,k1,k2,i1,j1,p);
						 if(r1 == 0)
						  {R[p] = k1;
						   R[p+1] = k2;
						   R[p+2] = i1;
                           R[p+3] = j1;
						   p += 4;
						  }
					    }
					  }
				   }
				 }
			   }
              for(h1 = -4; h1 <= 4; h1 += 8)
               {k1 = i1 + h1;
                if(k1 > 0 && k1 < 18)
                 {for(h2 = -2; h2 <= 2; h2 += 4)
	               {k2 = j1 + h2;
                     if(k2 > 0 && k2 < 18)
					  {m2 = Z[d+k1]; m2 = Z[m2+k2];
	                   if(m2 != 0x00200104 &&
						  Z[m2+2] == 0x00200A50 &&
						  Z[m2+4] != g)
					    {r1 = dopusthod(b,k1,k2,i1,j1,p);
						 if(r1 == 0)
						  {R[p] = k1;
						   R[p+1] = k2;
						   R[p+2] = i1;
                           R[p+3] = j1;
						   p += 4;
						  }
					    }
					  }
				   }
				 }
			   }
			 }
		   }
	     }
	   }
	 }
    for(f1 = -4; f1 <= 4; f1 += 8)  // hod konja - vertik. shag
     {i1 = i + f1;                 // menshe
      if(i1 > 0 && i1 < 18)
       {for(f2 = -2; f2 <= 2; f2 += 4)
	     {j1 = j + f2;
          if(j1 > 0 && j1 < 18)
           {m = Z[d+i1]; m = Z[m+j1];
            if(m == 0x00200104 || Z[m+4] == g)
	     	 {for(h1 = -2; h1 <= 2; h1 += 4)
               {k1 = i1 + h1;
                if(k1 != 0 && k1 < 18)
                 {for(h2 = -4; h2 <= 4; h2 += 8)
	               {k2 = j1 + h2;
                     if(k2 > 0 && k2 < 18)
					  {m2 = Z[d+k1]; m2 = Z[m2+k2];
	                   if(m2 != 0x00200104 &&
						  Z[m2+2] == 0x00200A50 &&
						  Z[m2+4] != g)
					    {r1 = dopusthod(b,k1,k2,i1,j1,p);
						 if(r1 == 0)
						  {R[p] = k1;
						   R[p+1] = k2;
						   R[p+2] = i1;
                           R[p+3] = j1;
						   p += 4;
						  }
					    }
					  }
				   }
				 }
			   }
              for(h1 = -4; h1 <= 4; h1 += 8)
               {k1 = i1 + h1;
                if(k1 > 0 && k1 < 18)
                 {for(h2 = -2; h2 <= 2; h2 += 4)
	               {k2 = j1 + h2;
                     if(k2 > 0 && k2 < 18)
					  {m2 = Z[d+k1]; m2 = Z[m2+k2];
	                   if(m2 != 0x00200104 &&
						  Z[m2+2] == 0x00200A50 &&
						  Z[m2+4] != g)
					    {r1 = dopusthod(b,k1,k2,i1,j1,p);
						 if(r1 == 0)
						  {R[p] = k1;
						   R[p+1] = k2;
						   R[p+2] = i1;
                           R[p+3] = j1;
						   p += 4;
						  }
					    }
					  }
				   }
				 }
			   }
			 }
		   }
	     }
	   }
	 }
	for(f1 = -4; f1 <= 4; f1 += 2) // ataka korolem
	 {i1 = i + f1;
	  if(i1 > 0 && i1 < 18)
	   {for(f2 = - 4; f2 <= 4; f2 += 2)
	     {j1 = j + f2;
	      if(j1 > 0 && j1 < 18 && (f1 != 0 || f2 != 0))
		   {m = Z[d+i1]; m = Z[m+j1];
		    if(m != 0x00200104 && Z[m+2] == 0x00200A52
               && Z[m+4] != g)
			 {q = mem(8); // pole, otkuda hod
              if(q == 0)return;
              Z[q+2] = (i1 >> 1) + 0x00200104; Z[q+3] = 0;
              Z[q+4] = (j1 >> 1) + 0x00200104; Z[q+5] = 0;
              *st = q; st++;
			  q = mem(8); // blank polja, kuda hod
              if(q == 0)return;
              Z[q+2] = 0x00200104; Z[q+3] = 0;
              Z[q+4] = 0x00200104; Z[q+5] = 0;
              *st = q; st++;
     	      for(h1 = -2; h1 <= 2; h1 += 2)
			   {k1 = i1 + h1; n1 = k1-i;
			    if(k1 != 0 && k1 < 18 && -2 <= n1 && n1 <= 2)
				 {for(h2 = -2; h2 <= 2; h2 += 2)
				   {k2 = j1 + h2; n2 = k2 - j;
				    if(k2 != 0 && k2 < 18 &&
					   (h1 != 0 || h2 != 0) &&
                        -2 <= n2 && n2 <= 2 &&
						(n1 != 0 || n2 != 0)
					   )
					 {m1 = Z[d+k1]; m1 = Z[m1+k2];
					  if(m1 == 0x00200104 || Z[m1+4] == g)
					   {q = *(st-1);
					    Z[q+2] = (k1 >> 1) + 0x00200104;
						Z[q+4] = (k2 >> 1) + 0x00200104;
                        r = oprhod(b,*(st-2),q);
				        r = ataki(r,Z[q+2],Z[q+4],Z[m+4],0,1);
                        if(r == 0)
                         {R[p] = i1;
						  R[p+1] = j1;
						  R[p+2] = k1;
                          R[p+3] = k2;
						  p += 4;
						 }
					   }
					 }
				   }
				 }
			   }
			 }
		   }
	     }
	   }
	 }
	for(f1 = -2; f1 <= 2; f1 += 4) // ataka peshkoj
	 {i1 = i+f1;
	  if(i1 != 0 && i1 < 18)
	   {for(f2 = 4; f2 <= 6; f2 += 2) // prjamaj ataka
	     {j1 = 0;
	      if(g == 0x00200104)
		   {if(f2 == 4 || j == 8)
	         {j1 = j + f2;}
		   }
		  else
		   {if(f2 == 4 || j == 10)
		     {j1 = j - f2;}
		   }
		  if(j1 > 0 && j1 < 18)
		   {m1 = Z[d+i1]; m = Z[m1+j1];
		    if(m != 0x00200104 && Z[m+2] == 0x00200A4D &&
               Z[m+4] != g)
			 {k1 = 0; // indikator dopustimosti hoda
			  if(g == 0x00200104)
			   {k2 = j + 2;
			    for(r = k2; r < j1; r += 2)
				 {if(Z[m1+r] != 0x00200104)
				   {k1 = 1;
				   }
				 }
			   }
			  else
               {k2 = j - 2;
			    for(r = k2; r > j1; r -= 2)
				 {if(Z[m1+r] != 0x00200104)
				   {k1 = 1;
				   }
				 }
			   }
              if(k1 == 0)
			   {r1 = dopusthod(b,i1,j1,i1,k2,p);
				if(r1 == 0)
		         {R[p] = i1;
			      R[p+1] = j1;
			      R[p+2] = i1;
                  R[p+3] = k2;
		          p += 4;
			     }
			   }
			 }
		   }
	     }
	    for(f2 = -2; f2 <= 2; f2 += 4) // ataka so vzjatiem
		 {k1 = i1 + f2;
		  if(k1 != 0 && k1 < 18)
		   {if(g == 0x00200104)
		     {j1 = j+2; k2 = j+4;
		     }
		    else
			 {j1 = j-2; k2 = j-4;
		     }
		    if(0 < j1 && 0< k2 && j1 < 18 && k2 < 18)
			 {m1 = Z[d+k1]; m = Z[m1 + k2];
			  if(m != 0x00200104 && Z[m+2] == 0x00200A4D
                 && Z[m+4] != g)
			   {m1 = Z[d+i1]; m = Z[m1+j1];
			    if(m != 0x00200104 && Z[m+4] == g)
				 {r1 = dopusthod(b,k1,k2,i1,j1,p);
				  if(r1 == 0)
		           {R[p] = k1;
			        R[p+1] = k2;
			        R[p+2] = i1;
                    R[p+3] = j1;
		            p += 4;
			       }
				 }
			   }
			 }
		   }
		 }
	   }
	 }
   }
  q = 0;
  s = st;
  while(q < p)
   {t = st;
    m = mem(8);
    if(m == 0)return;
    Z[m+2] = ((R[q]>>1)+0x00200104); Z[m+3] = 0;
    Z[m+4] = ((R[q+1]>>1)+0x00200104); Z[m+5] = 0;
    *st = m; st++;
    m = mem(8);
    if(m == 0)return;
    Z[m+2] = ((R[q+2]>>1)+0x00200104); Z[m+3] = 0;
    Z[m+4] = ((R[q+3]>>1)+0x00200104); Z[m+5] = 0;
    *st = m; st++;
	m = text1(t);
	*st = m; st++;
	q += 4;
   }
  q = text1(s);
  opr(*(a+3),q);
 }

 void smzashita(UINT*a) // operator "shahmblok(smzashita...)"

 {UINT b,c,d,e,e1,f,g,i,j,i1,j1,k1,k2,k3,k4,m,m1,m2,p,q,r,
       *s,*t;
  int f1,f2,i2,j2;
  b = *(a+1); c = *(a+2); // b - shahm.pozicia;
                          // c - atakuemoe pole;
  d = Z[b+2]; // d - matrica pozicii
  i = Z[c+2] - 0x00200104; i <<= 1; // i,j - smeshenija
  j = Z[c+4] - 0x00200104; j <<= 1; // atakuemogo polja
  c = *(a+3); // c - atakujushee pole
  i1 = Z[c+2] - 0x00200104; i1 <<= 1; // i1,j1 - smeshenija
  j1 = Z[c+4] - 0x00200104; j1 <<= 1; // atakujushego
                                            // polja
  e = Z[d+i]; e = Z[e+j]; // e - atakuemaja figura
         // v R sozdajetsja spisok chetverok (A1 A2 A3 A4),
         // gde (A1,A2) - pole figuri, delajushej hod;
         // (A3,A4) - kuda ona delaet hod
  p = 0; // p - pervaja jachejka v R posle spiska chetverok
  f = Z[d+i1]; f = Z[f+j1]; // f - atakujushaja figura
  if(e != 0x00200104 && Z[f+2] != 0x00200A50)
   {g = Z[e+4]; // g - cvet atakuemoj figuri
    if(Z[f+4] == g)
	 {if(g == 0x00200104)
	   {g = 0x00200105;}
      else
	   {g = 0x00200104;}
	 }
    f1 = (i == i1 ? 0 : (i < i1 ? 2 : -2)); // napr. vektor
	f2 = (j == j1 ? 0 : (j < j1 ? 2 : -2));
    k1 = i+f1; k2 = j+f2;
	while(k1 != i1 || k2 != j1)
	   {for(i2 = -2; i2 <= 2; i2 += 2)
	     {for(j2 = -2; j2 <= 2; j2 += 2)
	       {if(((f1+i2) != 0 || (f2+j2) != 0) &&
		        (f1 != i2 || f2 != j2)&& (i2 != 0 || j2 != 0))
	         {e1 = 0; // indikator okonchanija cicla
	          k3 = k1; k4 = k2; // tekushee pole
	          while(e1 == 0)
			   {k3 += i2; k4 += j2;
			    if(k3 == 0 || k3 == 18 || k4 == 0 || k4 == 18)
				 {e1 = 1;}
				else
				 {m = Z[d+k3]; m = Z[m+k4];
				  if(m != 0x00200104)
				   {e1 = 1;
				    if(Z[m+4] == g)
					 {if(Z[m+2] == 0x00200A51 ||
					     (Z[m+2] == 0x00200A4F && (i2 == 0 ||
						  j2 == 0)) ||
						 (Z[m+2] == 0x00200A4E && i2 != 0 &&
						  j2 != 0))
					   {r = dopusthod(b,k3,k4,k1,k2,p);
				        if(r == 0)
		                 {R[p] = k3;
			              R[p+1] = k4;
			              R[p+2] = k1;
                          R[p+3] = k2;
		                  p += 4;
			             }
					   }
					 }
				   }
				 }
			   }
	         }
	       }
	     }
        for(i2 = -2; i2 <= 2; i2 += 4) // hod konja -
			                    // vertik. shag bolshe
		 {k3 = k1 + i2;
          if(k3 != 0 && k3 < 18)
           {for(j2 = -4; j2 <= 4; j2 += 8)
	         {k4 = k2 + j2;
              if(k4 > 0 && k4 < 18)
               {m = Z[d+k3]; m = Z[m+k4];
			    if(m != 0x00200104 && Z[m+4] == g &&
					Z[m+2] == 0x00200A50)
				 {r = dopusthod(b,k3,k4,k1,k2,p);
				  if(r == 0)
		           {R[p] = k3;
			        R[p+1] = k4;
			        R[p+2] = k1;
                    R[p+3] = k2;
		            p += 4;
			       }
				 }
			   }
		     }
		   }
		 }
	    for(i2 = -4; i2 <= 4; i2 += 8) // hod konja -
			                    // vertik. shag menshe
		 {k3 = k1 + i2;
          if(k3 > 0 && k3 < 18)
           {for(j2 = -2; j2 <= 2; j2 += 4)
	         {k4 = k2 + j2;
              if(k4 > 0 && k4 < 18)
               {m = Z[d+k3]; m = Z[m+k4];
			    if(m != 0x00200104 && Z[m+4] == g &&
					Z[m+2] == 0x00200A50)
				 {r = dopusthod(b,k3,k4,k1,k2,p);
				  if(r == 0)
		           {R[p] = k3;
			        R[p+1] = k4;
			        R[p+2] = k1;
                    R[p+3] = k2;
		            p += 4;
			       }
				 }
			   }
		     }
		   }
		 }
        if(f1 != 0)  // zashita peshkoj
		 {m1 = Z[d+k1];
	      k3 = (g == 0x00200104 ? k2-2 : k2+2); //malij shag
		  if(k3 != 0 && k3 < 18)
		   {m = Z[m1+k3];
		    if(Z[m+2] == 0x00200A4D && Z[m+4] == g)
			 {r = dopusthod(b,k1,k3,k1,k2,p);
			  if(r == 0)
		       {R[p] = k1;
			    R[p+1] = k3;
			    R[p+2] = k1;
                R[p+3] = k2;
		        p += 4;
			   }
			 }
		   }
		  k3 = 0; // bolshoj shag
		  if(g == 0x00200104)
		   {if(k2 == 8 && Z[m1+6] == 0x00200104)
		     {k3 = 4;}
		   }
		  else
		   {if(k2 == 10 && Z[m1+12] == 0x00200104)
		     {k3 = 14;}
		   }
		  if(k3 != 0)
		   {m = Z[m1+k3];
		    if(Z[m+2] == 0x00200A4D && Z[m+4] == g)
			 {r = dopusthod(b,k1,k3,k1,k2,p);
			  if(r == 0)
		       {R[p] = k1;
			    R[p+1] = k3;
			    R[p+2] = k1;
                R[p+3] = k2;
		        p += 4;
			   }
			 }
		   }
		  e1 = Z[b+4]; // vzjatie na prohode
		  if(e1 != 0x00200104)
		   {r = Z[e1+4];
		    e1 = Z[e1+2];
		    k3 = Z[r+2] - 0x00200104; k3 <<= 1;
			if(k3 == k1)
			 {m2 = 0;
			  if(g == 0x00200104)
			   {if(Z[r+4] == 0x00200109 && k2 == 12 &&
			       Z[e1+4] == 0x0020010B)
			     {m2 = 1;}
			   }
			  else
			   {if(Z[r+4] == 0x00200108 && k2 == 6 &&
			       Z[e1+4] == 0x00200106)
			     {m2 = 1;}
			   }
			  k4 = Z[r+4] - 0x00200104; k4 <<= 1;
			  m = Z[m1+k4];
			  if(m != 0x00200104 && Z[m+2] == 0x00200A4D)
			  {k4 = (g == 0x00200104 ? 10 : 8);
			   for(i2 = -2 ; i2 <= 2; i2 += 4)
			    {k3 = k1 + i2;
			     if(k3 != 0 && k3 < 18)
				  {m = Z[d+k3]; m = Z[m+k4];
				   if(m != 0 && Z[m+2] == 0x00200A4D
					  && Z[m+4] == g)
				    {r = dopusthod(b,k3,k4,k1,k2,p);
			         if(r == 0)
		              {R[p] = k3;
			           R[p+1] = k4;
			           R[p+2] = k1;
                       R[p+3] = k2;
		               p += 4;
			          }

				    }
				  }
			    }
			  }
			 }
		   }
		 }
		k1 += f1; k2 += f2;
	   }
   }
  q = 0;
  s = st;
  while(q < p)
   {t = st;
    m = mem(8);
    if(m == 0)return;
    Z[m+2] = ((R[q]>>1)+0x00200104); Z[m+3] = 0;
    Z[m+4] = ((R[q+1]>>1)+0x00200104); Z[m+5] = 0;
    *st = m; st++;
    m = mem(8);
    if(m == 0)return;
    Z[m+2] = ((R[q+2]>>1)+0x00200104); Z[m+3] = 0;
    Z[m+4] = ((R[q+3]>>1)+0x00200104); Z[m+5] = 0;
    *st = m; st++;
	m = text1(t);
	*st = m; st++;
	q += 4;
   }
  q = text1(s);
  opr(*(a+4),q);
 }
void shahpomeha(UINT*a) // operator "shahmblok(shahpomeha...)"

{UINT b,c,d,e,e1,g,i,j,k1,k2,k3,k4,m,p,q,*s,*t;
 int i1,j1;
 b = *(a+1); c = *(a+2); // b - shahm.pozicia;
                          // c - pole;
 d = Z[b+2]; // d - matrica pozicii
 i = Z[c+2] - 0x00200104; i <<= 1; // i,j - smeshenija
 j = Z[c+4] - 0x00200104; j <<= 1; // polja
 m = Z[d+i]; m = Z[m+j];
 g = Z[m+4]; // g - cvet figuri
             // v R sozdajetsja spisok chetverok (A1 A2 A3 A4),
             // gde (A1,A2) - pole zashishajushej figuri,
             // (A3,A4) - pole zashishaemoj figuri
 p = 0; // p - pervaja svobodnaja jachejka v R
 for(i1 = -2; i1 <= 2; i1 += 2)
  {for(j1 = -2; j1 <= 2; j1 += 2)
    {if(i1 != 0 || j1 != 0)
      {k1 = i+i1; k2 = j+j1;
       e = 0;
	   while(e == 0)
		 {if(k1 == 0 || k1 == 18 || k2 == 0 || k2 == 18)
	       {e = 1;}
	      else
		  {m = Z[d+k1]; m = Z[m+k2];
	        if(m != 0x00200104)
		     {e = 1;
			  if(Z[m+4] == g && (Z[m+2] == 0x00200A51 ||
			     (Z[m+2] == 0x00200A4F &&
			      (i1 == 0 || j1 == 0)) ||
                 (Z[m+2] == 0x00200A4E &&
				   i1 != 0 && j1 != 0)))
			   {k3 = i-i1; k4 = j-j1;
                e1 = 0;
	            while(e1 == 0)
	             {if(k3 == 0 || k3 == 18 ||
				     k4 == 0 || k4 == 18)
	               {e1 = 1;}
                  else
	               {m = Z[d+k3]; m = Z[m+k4];
	                if(m != 0x00200104)
		             {e1 = 1;
			          if(Z[m+4] == g)
			           {R[p] = k1;
					    R[p+1] = k2;
						R[p+2] = k3;
						R[p+3] = k4;
						p += 4;
			           }
			         }
			        else
		        	 {k3 -= i1; k4 -= j1;}
				   }
				 }
			   }
		     }
		    k1 += i1; k2 += j1;
	       }
	     }
      }
    }
  }
 q = 0;
 s = st;
 while(q < p)
  {t = st;
   m = mem(8);
   if(m == 0)return;
   Z[m+2] = ((R[q]>>1)+0x00200104); Z[m+3] = 0;
   Z[m+4] = ((R[q+1]>>1)+0x00200104); Z[m+5] = 0;
   *st = m; st++;
   m = mem(8);
   if(m == 0)return;
   Z[m+2] = ((R[q+2]>>1)+0x00200104); Z[m+3] = 0;
   Z[m+4] = ((R[q+3]>>1)+0x00200104); Z[m+5] = 0;
   *st = m; st++;
   m = text1(t);
   *st = m; st++;
   q += 4;
  }
 q = text1(s);
 opr(*(a+3),q);
}

void shahblock(UINT*a) // operator "shahmblok(shahblock...)"

{UINT b,c,d,e,e1,g,i,j,k1,k2,k3,k4,m,p,q,*s,*t;
 int i1,j1;
 b = *(a+1); c = *(a+2); // b - shahm.pozicia;
                          // c - pole;
 d = Z[b+2]; // d - matrica pozicii
 i = Z[c+2] - 0x00200104; i <<= 1; // i,j - smeshenija
 j = Z[c+4] - 0x00200104; j <<= 1; // polja
 m = Z[d+i]; m = Z[m+j];
 g = Z[m+4]; // g - cvet figuri
             // v R sozdajetsja spisok chetverok (A1 A2 A3 A4),
             // gde (A1,A2) - pole zashishajushej figuri,
             // (A3,A4) - pole zashishaemoj figuri
 p = 0; // p - pervaja svobodnaja jachejka v R
 for(i1 = -2; i1 <= 2; i1 += 2)
  {for(j1 = -2; j1 <= 2; j1 += 2)
    {if(i1 != 0 || j1 != 0)
      {k1 = i+i1; k2 = j+j1;
       e = 0;
	   while(e == 0)
		 {if(k1 == 0 || k1 == 18 || k2 == 0 || k2 == 18)
	       {e = 1;}
	      else
		  {m = Z[d+k1]; m = Z[m+k2];
	        if(m != 0x00200104)
		     {e = 1;
			  if(Z[m+4] != g && (Z[m+2] == 0x00200A51 ||
			     (Z[m+2] == 0x00200A4F &&
			      (i1 == 0 || j1 == 0)) ||
                 (Z[m+2] == 0x00200A4E &&
				   i1 != 0 && j1 != 0)))
			   {k3 = i-i1; k4 = j-j1;
                e1 = 0;
	            while(e1 == 0)
	             {if(k3 == 0 || k3 == 18 ||
				     k4 == 0 || k4 == 18)
	               {e1 = 1;}
                  else
	               {m = Z[d+k3]; m = Z[m+k4];
	                if(m != 0x00200104)
		             {e1 = 1;
			          if(Z[m+4] != g)
			           {R[p] = k1;
					    R[p+1] = k2;
						R[p+2] = k3;
						R[p+3] = k4;
						p += 4;
			           }
			         }
			        else
		        	 {k3 -= i1; k4 -= j1;}
				   }
				 }
			   }
		     }
		    k1 += i1; k2 += j1;
	       }
	     }
      }
    }
  }
 q = 0;
 s = st;
 while(q < p)
  {t = st;
   m = mem(8);
   if(m == 0)return;
   Z[m+2] = ((R[q]>>1)+0x00200104); Z[m+3] = 0;
   Z[m+4] = ((R[q+1]>>1)+0x00200104); Z[m+5] = 0;
   *st = m; st++;
   m = mem(8);
   if(m == 0)return;
   Z[m+2] = ((R[q+2]>>1)+0x00200104); Z[m+3] = 0;
   Z[m+4] = ((R[q+3]>>1)+0x00200104); Z[m+5] = 0;
   *st = m; st++;
   m = text1(t);
   *st = m; st++;
   q += 4;
  }
 q = text1(s);
 opr(*(a+3),q);
}

void shahsvjazka(UINT*a) // operator "shahmblok(shahsvjazka...)"

{UINT b,c,d,e,e1,g,i,j,k1,k2,k3,k4,m,p,q,*s,*t;
 int i1,j1;
 b = *(a+1); c = *(a+2); // b - shahm.pozicia;
                          // c - pole;
 d = Z[b+2]; // d - matrica pozicii
 i = Z[c+2] - 0x00200104; i <<= 1; // i,j - smeshenija
 j = Z[c+4] - 0x00200104; j <<= 1; // polja
 m = Z[d+i]; m = Z[m+j];
 g = Z[m+4]; // g - cvet figuri
             // v R sozdajetsja spisok chetverok (A1 A2 A3 A4),
             // gde (A1,A2) - pole zashishajushej figuri,
             // (A3,A4) - pole zashishaemoj figuri
 p = 0; // p - pervaja svobodnaja jachejka v R
 for(i1 = -2; i1 <= 2; i1 += 2)
  {for(j1 = -2; j1 <= 2; j1 += 2)
    {if(i1 != 0 || j1 != 0)
      {k1 = i+i1; k2 = j+j1;
       e = 0;
	   while(e == 0)
		 {if(k1 == 0 || k1 == 18 || k2 == 0 || k2 == 18)
	       {e = 1;}
	      else
		  {m = Z[d+k1]; m = Z[m+k2];
	        if(m != 0x00200104)
		     {e = 1;
			  if(Z[m+4] != g && (Z[m+2] == 0x00200A51 ||
			     (Z[m+2] == 0x00200A4F &&
			      (i1 == 0 || j1 == 0)) ||
                 (Z[m+2] == 0x00200A4E &&
				   i1 != 0 && j1 != 0)))
			   {k3 = i-i1; k4 = j-j1;
                e1 = 0;
	            while(e1 == 0)
	             {if(k3 == 0 || k3 == 18 ||
				     k4 == 0 || k4 == 18)
	               {e1 = 1;}
                  else
	               {m = Z[d+k3]; m = Z[m+k4];
	                if(m != 0x00200104)
		             {e1 = 1;
			          if(Z[m+4] == g)
			           {R[p] = k1;
					    R[p+1] = k2;
						R[p+2] = k3;
						R[p+3] = k4;
						p += 4;
			           }
			         }
			        else
		        	 {k3 -= i1; k4 -= j1;}
				   }
				 }
			   }
		     }
		    k1 += i1; k2 += j1;
	       }
	     }
      }
    }
  }
 q = 0;
 s = st;
 while(q < p)
  {t = st;
   m = mem(8);
   if(m == 0)return;
   Z[m+2] = ((R[q]>>1)+0x00200104); Z[m+3] = 0;
   Z[m+4] = ((R[q+1]>>1)+0x00200104); Z[m+5] = 0;
   *st = m; st++;
   m = mem(8);
   if(m == 0)return;
   Z[m+2] = ((R[q+2]>>1)+0x00200104); Z[m+3] = 0;
   Z[m+4] = ((R[q+3]>>1)+0x00200104); Z[m+5] = 0;
   *st = m; st++;
   m = text1(t);
   *st = m; st++;
   q += 4;
  }
 q = text1(s);
 opr(*(a+3),q);
}
void blokataki(UINT*a) // operator "shahmblok(blokataki...)"

{UINT b,c,d,e,e1,g,i,j,k1,k2,k3,k4,m,p,q,*s,*t;
 int i1,j1;
 b = *(a+1); c = *(a+2); // b - shahm.pozicia;
                          // c - pole;
 d = Z[b+2]; // d - matrica pozicii
 i = Z[c+2] - 0x00200104; i <<= 1; // i,j - smeshenija
 j = Z[c+4] - 0x00200104; j <<= 1; // polja
 m = Z[d+i]; m = Z[m+j];
 g = Z[m+4]; // g - cvet figuri
             // v R sozdajetsja spisok chetverok (A1 A2 A3 A4),
             // gde (A1,A2) - pole zashishajushej figuri,
             // (A3,A4) - pole zashishaemoj figuri
 g = 0x00200104 + (0x00200105 - g); // perehodim k protivopolognomu cvetu
 p = 0; // p - pervaja svobodnaja jachejka v R
 for(i1 = -2; i1 <= 2; i1 += 2)
  {for(j1 = -2; j1 <= 2; j1 += 2)
    {if(i1 != 0 || j1 != 0)
      {k1 = i+i1; k2 = j+j1;
       e = 0;
	   while(e == 0)
		 {if(k1 == 0 || k1 == 18 || k2 == 0 || k2 == 18)
	       {e = 1;}
	      else
		  {m = Z[d+k1]; m = Z[m+k2];
	        if(m != 0x00200104)
		     {e = 1;
			  if(Z[m+4] != g && (Z[m+2] == 0x00200A51 ||
			     (Z[m+2] == 0x00200A4F &&
			      (i1 == 0 || j1 == 0)) ||
                 (Z[m+2] == 0x00200A4E &&
				   i1 != 0 && j1 != 0)))
			   {k3 = i-i1; k4 = j-j1;
                e1 = 0;
	            while(e1 == 0)
	             {if(k3 == 0 || k3 == 18 ||
				     k4 == 0 || k4 == 18)
	               {e1 = 1;}
                  else
	               {m = Z[d+k3]; m = Z[m+k4];
	                if(m != 0x00200104)
		             {e1 = 1;
			          if(Z[m+4] == g)
			           {R[p] = k1;
					    R[p+1] = k2;
						R[p+2] = k3;
						R[p+3] = k4;
						p += 4;
			           }
			         }
			        else
		        	 {k3 -= i1; k4 -= j1;}
				   }
				 }
			   }
		     }
		    k1 += i1; k2 += j1;
	       }
	     }
      }
    }
  }
 q = 0;
 s = st;
 while(q < p)
  {t = st;
   m = mem(8);
   if(m == 0)return;
   Z[m+2] = ((R[q]>>1)+0x00200104); Z[m+3] = 0;
   Z[m+4] = ((R[q+1]>>1)+0x00200104); Z[m+5] = 0;
   *st = m; st++;
   m = mem(8);
   if(m == 0)return;
   Z[m+2] = ((R[q+2]>>1)+0x00200104); Z[m+3] = 0;
   Z[m+4] = ((R[q+3]>>1)+0x00200104); Z[m+5] = 0;
   *st = m; st++;
   m = text1(t);
   *st = m; st++;
   q += 4;
  }
 q = text1(s);
 opr(*(a+3),q);
}
 void kontrpolja(UINT*a) // operator "shahmblok(kontrpolja...)"

 {UINT b,c,d,e,f,g,p,q,*s,m;
  int i,j,h1,h2,k1,k2,m1,m2;

  b = *(a+1); c = *(a+2); // b - shahm.pozicia; c- pole;
  d = Z[b+2]; // d - matrica pozicii
  i = (int)(Z[c+2] - 0x00200104); i <<= 1; // i,j - smeshenija
  j = (int)(Z[c+4] - 0x00200104); j <<= 1; // polja
  e = Z[d+i]; e = Z[e+j]; // e - figura polja
         // v R sozdajetsja spisok par (A1 A2),
         // gde (A1,A2) - kontroliruemoe pole
  p = 0; // p - pervaja jachejka v R posle spiska par
  if(e != 0x00200104)
   {f = Z[e+2]; // f - tip figuri;
    g = Z[e+4]; // g - cvet figuri;
	if(f == 0x00200A4F || f == 0x00200A51) // ladja ili ferz
	 {for(k1 = 0; k1 < 2; k1++) // k1 - ukazatel stroki (0)
                                // libo stolbca (1)
	   {for(k2 = -2; k2 <= 2; k2 += 4) // k2 - smeshenie
	     {if(k1 == 0)
	       {h1 = 0; h2 = k2;}
		  else
		   {h1 = k2; h2 = 0;}
	      m1 = i; m2 = j; // tekushie smeshenija
          e = 0; // indikator konca cicla
          while(e == 0)
		   {m1 += h1; m2 += h2;
	        if(m1 == 0 || m1 == 18 || m2 == 0 || m2 == 18)
			 {e = 1;}
			else
			 {R[p] = m1; R[p+1] = m2;
			  p += 2;
			 }
		   }
	     }
	   }
	 }
    if(f == 0x00200A4E || f == 0x00200A51) // slon ili ferz
	 {for(h1 = -2; h1 <= 2; h1 += 4) // h1 - vertik.shag
	   {for(h2 = -2; h2 <= 2; h2 += 4) // h2 - goriz.shag
	     {m1 = i; m2 = j; // tekushie smeshenija
          e = 0; // indikator konca cicla
          while(e == 0)
		   {m1 += h1; m2 += h2;
	        if(m1 == 0 || m1 == 18 || m2 == 0 || m2 == 18)
			 {e = 1;}
			else
			 {R[p] = m1; R[p+1] = m2;
			  p += 2;
			 }
		   }
	     }
	   }
	 }
    if(f == 0x00200A50) // konb
	 {for(h1 = -2; h1 <= 2; h1 += 4)// hod konja - vertik. shag
       {m1 = i + h1;                // bolshe
        if(m1 != 0 && m1 < 18)
         {for(h2 = -4; h2 <= 4; h2 += 8)
	       {m2 = j + h2;
            if(m2 > 0 && m2 < 18)
             {R[p] = m1; R[p+1] = m2;
			  p += 2;
			 }
           }
         }
       }
      for(h1 = -4; h1 <= 4; h1 += 8) // hod konja - vertik. shag
       {m1 = i + h1;                 // menshe
        if(m1 > 0 && m1 < 18)
         {for(h2 = -2; h2 <= 2; h2 += 4)
           {m2 = j + h2;
            if(m2 != 0 && m2 < 18)
             {R[p] = m1; R[p+1] = m2;
			  p += 2;
			 }
           }
         }
       }
     }
	if(f == 0x00200A52) // korol
	 {for(h1 = -2; h1 <= 2; h1 += 2)  // hod korolja
       {m1 = i + h1;
        if(m1 != 0 && m1 < 18)
         {for(h2 = -2; h2 <= 2; h2 += 2)
           {m2 = j + h2;
            if(m2 != 0 && m2 < 18 && (h1 != 0 || h2 != 0))
             {R[p] = m1; R[p+1] = m2;
			  p += 2;
			 }
		   }
		 }
	   }
	 }
	if(f == 0x00200A4D) // peshka
     {m1 = Z[d+i]; // tek. stolbec
	  for(k1 = -2; k1 <= 4; k1 += 4) // k1 - goriz. smeshenie
	   {h1 = i+k1;
	    if(h1 != 0 && h1 < 18)
		 {m1 = Z[d+h1]; // stolbec vzjatija
		  h2 = (g == 0x00200104 ? j+2 : j-2);
          if(h2 != 0 && h2 < 18)
		   {R[p] = h1; R[p+1] = h2;
			p += 2;
		   }
		 }
	   }
	 }
   }
  s = st;
  q = 0;
  while(q < p)
   {m = mem(8);
    if(m == 0)return;
    Z[m+2] = ((R[q]>>1)+0x00200104); Z[m+3] = 0;
    Z[m+4] = ((R[q+1]>>1)+0x00200104); Z[m+5] = 0;
    *st = m; st++;
    q += 2;
   }
  q = text1(s);
  opr(*(a+3),q);
 }

void shahmotdeljaet(UINT*a) // operator "shahmblok(shahmotdeljaet...)"

 {UINT b,c,d,e,e1,f,g,i,j,i1,j1,k1,k2,k3,k4,m,m1,m2,p,q,r,
       *s,*t;
  int f1,f2,i2,j2;
  b = *(a+1); c = *(a+2); // b - shahm.pozicia;
                          // c - zaslonjaemoe pole;
  d = Z[b+2]; // d - matrica pozicii
  i = Z[c+2] - 0x00200104; i <<= 1; // i,j - smeshenija
  j = Z[c+4] - 0x00200104; j <<= 1; // zaslonjaemogo polja
  c = *(a+3); // c - zaslonjajushee pole
  i1 = Z[c+2] - 0x00200104; i1 <<= 1; // i1,j1 - smeshenija
  j1 = Z[c+4] - 0x00200104; j1 <<= 1; // zaslonjajushego
                                      // polja
  e = Z[d+i]; e = Z[e+j]; // e - zaslonjaemaja figura
         // v R sozdajetsja spisok chetverok (A1 A2 A3 A4),
         // gde (A1,A2) - pole figuri, delajushej hod;
         // (A3,A4) - kuda ona delaet hod
  p = 0; // p - pervaja jachejka v R posle spiska chetverok
  f = Z[d+i1]; f = Z[f+j1]; // f - zaslonjajushaja figura
  g = Z[e+4]; // g - cvet figur
    f1 = (i == i1 ? 0 : (i < i1 ? 2 : -2)); // napr. vektor
	f2 = (j == j1 ? 0 : (j < j1 ? 2 : -2));
    k1 = i+f1; k2 = j+f2;
	while(k1 != i1 || k2 != j1)
	   {for(i2 = -2; i2 <= 2; i2 += 2)
	     {for(j2 = -2; j2 <= 2; j2 += 2)
	       {if(((f1+i2) != 0 || (f2+j2) != 0) &&
		        (f1 != i2 || f2 != j2)&& (i2 != 0 || j2 != 0))
	         {e1 = 0; // indikator okonchanija cicla
	          k3 = k1; k4 = k2; // tekushee pole
	          while(e1 == 0)
			   {k3 += i2; k4 += j2;
			    if(k3 == 0 || k3 == 18 || k4 == 0 ||k4 == 18)
				 {e1 = 1;}
				else
				 {m = Z[d+k3]; m = Z[m+k4];
				  if(m != 0x00200104)
				   {e1 = 1;
				    if(Z[m+4] == g)
					 {if(Z[m+2] == 0x00200A51 ||
					     (Z[m+2] == 0x00200A4F && (i2 == 0 ||
						  j2 == 0)) ||
						 (Z[m+2] == 0x00200A4E && i2 != 0 &&
						  j2 != 0))
					   {r = dopusthod(b,k3,k4,k1,k2,p);
				        if(r == 0)
		                 {R[p] = k3;
			              R[p+1] = k4;
			              R[p+2] = k1;
                          R[p+3] = k2;
		                  p += 4;
			             }
					   }
					 }
				   }
				 }
			   }
	         }
	       }
	     }
        for(i2 = -2; i2 <= 2; i2 += 4) // hod konja -
			                    // vertik. shag bolshe
		 {k3 = k1 + i2;
          if(k3 != 0 && k3 < 18)
           {for(j2 = -4; j2 <= 4; j2 += 8)
	         {k4 = k2 + j2;
              if(k4 > 0 && k4 < 18)
               {m = Z[d+k3]; m = Z[m+k4];
			    if(m != 0x00200104 && Z[m+4] == g &&
					Z[m+2] == 0x00200A50)
				 {r = dopusthod(b,k3,k4,k1,k2,p);
				  if(r == 0)
		           {R[p] = k3;
			        R[p+1] = k4;
			        R[p+2] = k1;
                    R[p+3] = k2;
		            p += 4;
			       }
				 }
			   }
		     }
		   }
		 }
	    for(i2 = -4; i2 <= 4; i2 += 8) // hod konja -
			                    // vertik. shag menshe
		 {k3 = k1 + i2;
          if(k3 > 0 && k3 < 18)
           {for(j2 = -2; j2 <= 2; j2 += 4)
	         {k4 = k2 + j2;
              if(k4 > 0 && k4 < 18)
               {m = Z[d+k3]; m = Z[m+k4];
			    if(m != 0x00200104 && Z[m+4] == g &&
					Z[m+2] == 0x00200A50)
				 {r = dopusthod(b,k3,k4,k1,k2,p);
				  if(r == 0)
		           {R[p] = k3;
			        R[p+1] = k4;
			        R[p+2] = k1;
                    R[p+3] = k2;
		            p += 4;
			       }
				 }
			   }
		     }
		   }
		 }
        if(f1 != 0)  // zashita peshkoj
		 {m1 = Z[d+k1];
	      k3 = (g == 0x00200104 ? k2-2 : k2+2); //malij shag
		  if(k3 != 0 && k3 < 18)
		   {m = Z[m1+k3];
		    if(Z[m+2] == 0x00200A4D && Z[m+4] == g)
			 {r = dopusthod(b,k1,k3,k1,k2,p);
			  if(r == 0)
		       {R[p] = k1;
			    R[p+1] = k3;
			    R[p+2] = k1;
                R[p+3] = k2;
		        p += 4;
			   }
			 }
		   }
		  k3 = 0; // bolshoj shag
		  if(g == 0x00200104)
		   {if(k2 == 8 && Z[m1+6] == 0x00200104)
		     {k3 = 4;}
		   }
		  else
		   {if(k2 == 10 && Z[m1+12] == 0x00200104)
		     {k3 = 14;}
		   }
		  if(k3 != 0)
		   {m = Z[m1+k3];
		    if(Z[m+2] == 0x00200A4D && Z[m+4] == g)
			 {r = dopusthod(b,k1,k3,k1,k2,p);
			  if(r == 0)
		       {R[p] = k1;
			    R[p+1] = k3;
			    R[p+2] = k1;
                R[p+3] = k2;
		        p += 4;
			   }
			 }
		   }
		  e1 = Z[b+4]; // vzjatie na prohode
		  if(e1 != 0x00200104)
		   {r = Z[e1+4];
		    e1 = Z[e1+2];
		    k3 = Z[r+2] - 0x00200104; k3 <<= 1;
			if(k3 == k1)
			 {m2 = 0;
			  if(g == 0x00200104)
			   {if(Z[r+4] == 0x00200109 && k2 == 12 &&
			       Z[e1+4] == 0x0020010B)
			     {m2 = 1;}
			   }
			  else
			   {if(Z[r+4] == 0x00200108 && k2 == 6 &&
			       Z[e1+4] == 0x00200106)
			     {m2 = 1;}
			   }
			  k4 = Z[r+4] - 0x00200104; k4 <<= 1;
			  m = Z[m1+k4];
			  if(m != 0x00200104 && Z[m+2] == 0x00200A4D)
			  {k4 = (g == 0x00200104 ? 10 : 8);
			   for(i2 = -2 ; i2 <= 2; i2 += 4)
			    {k3 = k1 + i2;
			     if(k3 != 0 && k3 < 18)
				  {m = Z[d+k3]; m = Z[m+k4];
				   if(m != 0 && Z[m+2] == 0x00200A4D
					  && Z[m+4] == g)
				    {r = dopusthod(b,k3,k4,k1,k2,p);
			         if(r == 0)
		              {R[p] = k3;
			           R[p+1] = k4;
			           R[p+2] = k1;
                       R[p+3] = k2;
		               p += 4;
			          }

				    }
				  }
			    }
			  }
			 }
		   }
		 }
		k1 += f1; k2 += f2;
	   }
  q = 0;
  s = st;
  while(q < p)
   {t = st;
    m = mem(8);
    if(m == 0)return;
    Z[m+2] = ((R[q]>>1)+0x00200104); Z[m+3] = 0;
    Z[m+4] = ((R[q+1]>>1)+0x00200104); Z[m+5] = 0;
    *st = m; st++;
    m = mem(8);
    if(m == 0)return;
    Z[m+2] = ((R[q+2]>>1)+0x00200104); Z[m+3] = 0;
    Z[m+4] = ((R[q+3]>>1)+0x00200104); Z[m+5] = 0;
    *st = m; st++;
	m = text1(t);
	*st = m; st++;
	q += 4;
   }
  q = text1(s);
  opr(*(a+4),q);
 }

 void skvoznhod(UINT*a) // operator "shahmblok(skvoznhod...)"

 {UINT b,c,d,e,f,p,q,m,n1,n2,*s,*t;
  int i,j,h1,h2,k1,k2,m1,m2;

  b = *(a+1); c = *(a+2); // b - shahm.pozicia; c- pole;
  d = Z[b+2]; // d - matrica pozicii
  i = (int)(Z[c+2] - 0x00200104); i <<= 1; // i,j - smeshenija
  j = (int)(Z[c+4] - 0x00200104); j <<= 1; // polja
  e = Z[d+i]; e = Z[e+j]; // e - figura polja
         // v R sozdajetsja spisok chetverok (A1 A2 A3 A4),
         // gde (A1,A2) - pole, kuda delaetsja hod;
         // (A3,A4) - otdeljajushee pole, zanjatoe figuroj
  p = 0; // p - pervaja svobodnaja jachejka v R
  if(e != 0x00200104)
   {f = Z[e+2]; // f - tip figuri;
  	if(f == 0x00200A4F || f == 0x00200A51) // ladja ili ferz
	 {for(k1 = 0; k1 < 2; k1++) // k1 - ukazatel stroki (0)
                                // libo stolbca (1)
	   {for(k2 = -2; k2 <= 2; k2 += 4) // k2 - shag smeshenija
	     {if(k1 == 0)
	       {h1 = 0; h2 = k2;}
		  else
		   {h1 = k2; h2 = 0;}
	      n1 = 0; n2 = 0; // pole otdeljajushej figuri
	      m1 = i; m2 = j; // tekushie smeshenija
          e = 0; // indikator konca cicla
          while(e == 0)
		   {m1 += h1; m2 += h2;
	        if(m1 == 0 || m1 == 18 || m2 == 0 || m2 == 18)
			 {e = 1;}
			else
			 {m = Z[d+m1]; m = Z[m+m2]; // m - sodergimoe polja
			  if(m != 0x00200104)
			   {if(n1 == 0 && n2 == 0)
			     {n1 = (m1 >> 1) + 0x00200104; n2 = (m2 >> 1) + 0x00200104;
			      R[p] = n1;
				  R[p+1] = n2;
				  R[p+2] = n1;
				  R[p+3] = n2;
				  p += 4;
			     }
			    else
				 {R[p] = (m1 >> 1)+ 0x00200104;
			      R[p+1] = (m2 >> 1) + 0x00200104;
			      R[p+2] = n1;
				  R[p+3] = n2;
				  p += 4;
				  break;
			     }
			   }
			  else
			   {if(n1 != 0 || n2 != 0)
			     {R[p] = (m1 >> 1)+ 0x00200104;
			      R[p+1] = (m2 >> 1) + 0x00200104;
			      R[p+2] = n1;
				  R[p+3] = n2;
				  p += 4;
				 }
			   }
			 }
		   }
	     }
	   }
	 }
	if(f == 0x00200A4E || f == 0x00200A51) // slon ili ferz
	 {for(h1 = -2; h1 <= 2; h1 += 4) // h1 - vertik.shag
	   {for(h2 = -2; h2 <= 2; h2 += 4) // h2 - goriz.shag
	     {n1 = 0; n2 = 0; // pole otdeljajushej figuri
	      m1 = i; m2 = j; // tekushie smeshenija
          e = 0; // indikator konca cicla
          while(e == 0)
		   {m1 += h1; m2 += h2;
	        if(m1 == 0 || m1 == 18 || m2 == 0 || m2 == 18)
			 {e = 1;}
			else
			 {m = Z[d+m1]; m = Z[m+m2]; // m - sodergimoe polja
			  if(m != 0x00200104)
			   {if(n1 == 0 && n2 == 0)
			     {n1 = (m1 >> 1) + 0x00200104; n2 = (m2 >> 1) + 0x00200104;
			      R[p] = n1;
				  R[p+1] = n2;
				  R[p+2] = n1;
				  R[p+3] = n2;
				  p += 4;
			     }
			    else
				 {R[p] = (m1 >> 1)+ 0x00200104;
			      R[p+1] = (m2 >> 1) + 0x00200104;
			      R[p+2] = n1;
				  R[p+3] = n2;
				  p += 4;
				  break;
			     }
			   }
			  else
			   {if(n1 != 0 || n2 != 0)
			     {R[p] = (m1 >> 1)+ 0x00200104;
			      R[p+1] = (m2 >> 1) + 0x00200104;
			      R[p+2] = n1;
				  R[p+3] = n2;
				  p += 4;
				 }
			   }
			 }
		   }
	     }
	   }
	 }
   }
  q = 0;
  s = st;
  while(q < p)
   {t = st;
    m = mem(8);
    if(m == 0)return;
    Z[m+2] = R[q]; Z[m+3] = 0;
    Z[m+4] = R[q+1]; Z[m+5] = 0;
    *st = m; st++;
    m = mem(8);
    if(m == 0)return;
    Z[m+2] = R[q+2]; Z[m+3] = 0;
    Z[m+4] = R[q+3]; Z[m+5] = 0;
    *st = m; st++;
    m = text1(t);
    *st = m; st++;
    q += 4;
   }
  q = text1(s);
  opr(*(a+3),q);
 }
