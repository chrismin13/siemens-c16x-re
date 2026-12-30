// io_adc_mux_prime @ 0e3084  (162 bytes)

/* WARNING: Removing unreachable block (ram,0x0e30d4) */
/* Boot external 8:1 analog mux prime: steps P3.12/P3.4/P2.8 across ch 0..7 waiting 1500 T1 ticks
   (4.0 ms) each, stores ADC ch6 (0xD4EC&0x3FF) into v_adc_mux[0..7] (0xF914..0xF923), selects
   prog_adc_mux_seq[0] */

void io_adc_mux_prime(void)

{
  ushort uVar1;
  short sVar2;
  bool bVar3;
  byte bVar4;
  bool bVar5;
  short sVar6;
  
  bVar3 = false;
  bVar5 = false;
  sVar6 = T1;
  bVar4 = 0;
  uVar1 = P3;
  P3 = uVar1 & 0xefff;
  uVar1 = P3;
  P3 = uVar1 & 0xffef;
  uVar1 = P2;
  P2 = uVar1 & 0xfeff;
  while (!bVar5) {
    sVar2 = T1;
    if ((0x5dc < (ushort)(sVar2 - sVar6)) && (!bVar5)) {
      sVar6 = T1;
      uVar1 = DAT_00d4ec;
      (&v_adc_mux)[bVar4] = uVar1 & 0x3ff;
      if (bVar3) {
        bVar5 = true;
      }
      else {
        bVar4 = bVar4 + 1;
        if (7 < bVar4) {
          bVar3 = true;
          bVar4 = (byte)prog_adc_mux_seq;
        }
      }
      if ((bVar4 & 1) == 0) {
        uVar1 = P3;
        P3 = uVar1 & 0xefff;
      }
      else {
        uVar1 = P3;
        P3 = uVar1 | 0x1000;
      }
      if ((bVar4 & 2) == 0) {
        uVar1 = P3;
        P3 = uVar1 & 0xffef;
      }
      else {
        uVar1 = P3;
        P3 = uVar1 | 0x10;
      }
      if ((bVar4 & 4) == 0) {
        uVar1 = P2;
        P2 = uVar1 & 0xfeff;
      }
      else {
        uVar1 = P2;
        P2 = uVar1 | 0x100;
      }
    }
  }
  return;
}


/* ---- disassembly ----
0e3084  mov [-r0],r9
0e3086  mov [-r0],r7
0e3088  mov [-r0],r6
0e308a  movb RL7,#0x0
0e308c  bclr r9.0x0
0e308e  mov r12,0xfe52
0e3092  movb RL6,#0x0
0e3094  bclr 0xffc4.0xc
0e3096  bclr 0xffc4.0x4
0e3098  bclr 0xffc0.0x8
0e309a  jmpa cc_UC,0x0e3116
0e309e  LAB_0e309e: mov r4,0xfe52
0e30a2  sub r4,r12
0e30a4  cmp r4,#0x5dc
0e30a8  jmpa cc_ULE,0x0e3116
0e30ac  jnb r9.0x0,0x0e30b4
0e30b0  jmpa cc_UC,0x0e3116
0e30b4  LAB_0e30b4: mov r12,0xfe52
0e30b8  mov r4,0xd4ec
0e30bc  and r4,#0x3ff
0e30c0  movbz r5,RL6
0e30c2  shl r5,#0x1
0e30c4  mov [r5+#0xf914],r4
0e30c8  cmpb RL7,#0x0
0e30ca  jmpa cc_EQ,0x0e30d8
0e30ce  cmpb RL7,#0x1
0e30d0  jmpa cc_EQ,0x0e30e2
0e30d4  jmpa cc_UC,0x0e30ec
0e30d8  LAB_0e30d8: addb RL6,#0x1
0e30da  cmpb RL6,#0x8
0e30de  jmpr cc_C,0x0e30ec
0e30e0  jmpr cc_UC,0x0e30e6
0e30e2  LAB_0e30e2: bset r9.0x0
0e30e4  jmpr cc_UC,0x0e30ec
0e30e6  LAB_0e30e6: addb RL7,#0x1
0e30e8  movb RL6,0x42c0
0e30ec  LAB_0e30ec: movbz r4,RL6
0e30ee  and r4,#0x1
0e30f0  cmp r4,#0x0
0e30f2  jmpr cc_EQ,0x0e30f8
0e30f4  bset 0xffc4.0xc
0e30f6  jmpr cc_UC,0x0e30fa
0e30f8  LAB_0e30f8: bclr 0xffc4.0xc
0e30fa  LAB_0e30fa: movbz r4,RL6
0e30fc  and r4,#0x2
0e30fe  cmp r4,#0x0
0e3100  jmpr cc_EQ,0x0e3106
0e3102  bset 0xffc4.0x4
0e3104  jmpr cc_UC,0x0e3108
0e3106  LAB_0e3106: bclr 0xffc4.0x4
0e3108  LAB_0e3108: movbz r4,RL6
0e310a  and r4,#0x4
0e310c  cmp r4,#0x0
0e310e  jmpr cc_EQ,0x0e3114
0e3110  bset 0xffc0.0x8
0e3112  jmpr cc_UC,0x0e3116
0e3114  LAB_0e3114: bclr 0xffc0.0x8
0e3116  LAB_0e3116: jb r9.0x0,0x0e311e
0e311a  jmpa cc_UC,0x0e309e
0e311e  LAB_0e311e: mov r6,[r0+]
0e3120  mov r7,[r0+]
0e3122  mov r9,[r0+]
0e3124  rets
*/
