// alt_isr_cc3_pwm_in @ 0eb3ee  (306 bytes)

/* vec 0x13 CC3IC (P2.3, bank 0xFBDC): debounced (200 us T1) PWM input on P2.3 (Smart Charge ALT_MON
   ~125 Hz); 8-sample moving avg high 0xF92C & period 0xF92E */

void alt_isr_cc3_pwm_in(void)

{
  ushort *puVar1;
  ushort *puVar2;
  short sVar3;
  undefined2 uVar4;
  undefined1 *puVar5;
  undefined2 *puVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  ushort in_r2;
  short in_r3;
  short in_r4;
  short sVar10;
  short in_r5;
  short unaff_r6;
  
  uVar9 = DAT_00fda4;
  DAT_00fda4 = uVar9 | 0x4000;
  if ((in_r2 & 1) == 0) {
    uVar4 = CC3;
    __atomic(4);
    uVar4 = T1;
    CC3 = uVar4;
    sVar10 = CC3;
    CC3 = sVar10 + 0x4b;
    uVar9 = CCM0;
    CCM0 = uVar9 & 0x8fff | 0x6000;
    uVar9 = CC3IC;
    CC3IC = uVar9 & 0xff7f;
  }
  else {
    uVar4 = DAT_00fda4;
    uVar9 = P2;
    if ((bool)(((byte)((ushort)uVar4 >> 8) & 0x20) >> 5 ^ (byte)((uVar9 & 8) >> 3))) {
      uVar7 = P2;
      uVar9 = DAT_00fda4;
      DAT_00fda4 = uVar9 & 0xdfff | ((uVar7 & 8) >> 3) << 0xd;
      uVar9 = DAT_00fda4;
      if ((uVar9 & 0x2000) == 0) {
        DAT_00f932 = in_r3;
        DAT_00f930 = (short)&DAT_0f1d4c + in_r3;
      }
      else {
        uVar9 = DAT_00fda4;
        if ((uVar9 & 0x1000) == 0) {
          uVar9 = DAT_00fda4;
          DAT_00fda4 = uVar9 | 0x1000;
          DAT_00f930 = (short)&DAT_0f1d4c + in_r3;
          uVar9 = DAT_00fda4;
          DAT_00fda4 = uVar9 & 0x7fff;
          puVar5 = (undefined1 *)0xf94a;
          uVar9 = 0xf95a;
          sVar10 = 8;
          do {
            puVar6 = (undefined2 *)(puVar5 + -2);
            puVar5 = puVar5 + -2;
            *puVar6 = 0;
            uVar9 = uVar9 - 2;
            *(undefined2 *)((uint3)(uVar9 & 0x3fff) + 0xf0000) = 0;
            sVar10 = sVar10 + -1;
          } while (sVar10 != 0);
        }
        else {
          sVar10 = DAT_00f932;
          sVar3 = DAT_00f934;
          DAT_00f938 = in_r3 - sVar3;
          DAT_00f936 = (in_r3 - sVar3) - (in_r3 - sVar10);
          puVar1 = (ushort *)(in_r4 + -0x6c6);
          uVar9 = *puVar1;
          uVar7 = DAT_00f936;
          if (0x1fff < uVar7) {
            uVar7 = 0x1fff;
            DAT_00f936 = 0x1fff;
          }
          *puVar1 = uVar7;
          puVar2 = (ushort *)(in_r4 + -0x6b6);
          uVar7 = *puVar2;
          uVar8 = DAT_00f938;
          if (0x1fff < uVar8) {
            uVar8 = 0x1fff;
            DAT_00f938 = 0x1fff;
          }
          *puVar2 = uVar8;
          sVar10 = in_r4 + 2;
          if (sVar10 == 0x10) {
            sVar10 = 0;
          }
          uVar8 = DAT_00fda4;
          if ((uVar8 & 0x8000) == 0) {
            if (sVar10 == 0xe) {
              uVar9 = DAT_00fda4;
              DAT_00fda4 = uVar9 | 0x8000;
            }
          }
          else {
            v_alt_mon_high = (unaff_r6 - uVar9) + *puVar1 >> 3;
            v_alt_mon_per = (in_r5 - uVar7) + *puVar2 >> 3;
          }
          v_alt_mon_cap_st = 0;
          uVar9 = DAT_00fda4;
          if ((uVar9 & 0x800) == 0) {
            DAT_00f930 = (short)&DAT_0f1d4c + in_r3;
          }
          else {
            uVar9 = CC3IC;
            CC3IC = uVar9 & 0xffbf;
            DAT_00f930 = in_r3 + 15000;
          }
        }
        DAT_00f934 = in_r3;
      }
    }
    uVar9 = DAT_00fda4;
    if ((uVar9 & 0x2000) == 0) {
      uVar9 = CCM0;
      CCM0 = uVar9 & 0x8fff | 0x1000;
    }
    else {
      uVar9 = CCM0;
      CCM0 = uVar9 & 0x8fff | 0x2000;
    }
    uVar9 = CC3IC;
    CC3IC = uVar9 & 0xff7f;
  }
  return;
}


/* ---- disassembly ----
0eb3ee  scxt 0xfe10,#0xfbdc
0eb3f2  nop
0eb3f4  bset 0xfda4.0xe
0eb3f6  jbc r2.0x0,0x0eb418
0eb3fa  mov r3,0xfe86
0eb3fe  mov r1,#0x4b
0eb402  bset r2.0x0
0eb404  atomic #0x4
0eb406  mov 0xfe86,0xfe52
0eb40a  add 0xfe86,r1
0eb40e  bfldh 0xff52,#0x70,#0x60
0eb412  bclr 0xff7e.0x7
0eb414  jmpa cc_UC,0x0eb51c
0eb418  LAB_0eb418: bcmp 0xfda4.0xd,0xffc0.0x3
0eb41c  jmpr cc_NN,0x0eb50c
0eb41e  bmov 0xfda4.0xd,0xffc0.0x3
0eb422  jb 0xfda4.0xd,0x0eb436
0eb426  mov 0xf932,r3
0eb42a  mov r0,#0x1d4c
0eb42e  add r0,r3
0eb430  mov 0xf930,r0
0eb434  jmpr cc_UC,0x0eb50c
0eb436  LAB_0eb436: jnb 0xfda4.0xc,0x0eb4e2
0eb43a  mov r1,r3
0eb43c  sub r1,0xf932
0eb440  mov r0,r3
0eb442  sub r0,0xf934
0eb446  mov 0xf938,r0
0eb44a  sub r0,r1
0eb44c  mov 0xf936,r0
0eb450  mov r0,#0xf93a
0eb454  add r0,r4
0eb456  sub r6,[r0]
0eb458  mov r1,0xf936
0eb45c  cmp r1,#0x2000
0eb460  jmpr cc_C,0x0eb46a
0eb462  mov r1,#0x1fff
0eb466  mov 0xf936,r1
0eb46a  LAB_0eb46a: mov [r0],r1
0eb46c  add r6,[r0]
0eb46e  mov r0,#0xf94a
0eb472  add r0,r4
0eb474  sub r5,[r0]
0eb476  mov r1,0xf938
0eb47a  cmp r1,#0x2000
0eb47e  jmpr cc_C,0x0eb488
0eb480  mov r1,#0x1fff
0eb484  mov 0xf938,r1
0eb488  LAB_0eb488: mov [r0],r1
0eb48a  add r5,[r0]
0eb48c  add r4,#0x2
0eb48e  cmp r4,#0x10
0eb492  jmpr cc_NE,0x0eb498
0eb494  mov r4,0xff1c
0eb498  LAB_0eb498: jb 0xfda4.0xf,0x0eb4a6
0eb49c  cmp r4,#0xe
0eb4a0  jmpr cc_NE,0x0eb4b6
0eb4a2  bset 0xfda4.0xf
0eb4a4  jmpr cc_UC,0x0eb4b6
0eb4a6  LAB_0eb4a6: mov r0,r6
0eb4a8  shr r0,#0x3
0eb4aa  mov 0xf92c,r0
0eb4ae  mov r0,r5
0eb4b0  shr r0,#0x3
0eb4b2  mov 0xf92e,r0
0eb4b6  LAB_0eb4b6: movb RL0,#0x0
0eb4b8  movb 0xf563,RL0
0eb4bc  jnb 0xfda4.0xb,0x0eb4d2
0eb4c0  bclr 0xff7e.0x6
0eb4c2  mov r0,#0x3a98
0eb4c6  add r0,r3
0eb4c8  mov 0xf930,r0
0eb4cc  bset r2.0x1
0eb4ce  bclr r2.0x2
0eb4d0  jmpr cc_UC,0x0eb4e0
0eb4d2  LAB_0eb4d2: mov r0,#0x1d4c
0eb4d6  add r0,r3
0eb4d8  mov 0xf930,r0
0eb4dc  bclr r2.0x1
0eb4de  bclr r2.0x2
0eb4e0  LAB_0eb4e0: jmpr cc_UC,0x0eb508
0eb4e2  LAB_0eb4e2: bset 0xfda4.0xc
0eb4e4  mov r0,#0x1d4c
0eb4e8  add r0,r3
0eb4ea  mov 0xf930,r0
0eb4ee  mov r5,#0x0
0eb4f0  mov r6,#0x0
0eb4f2  bclr 0xfda4.0xf
0eb4f4  mov r0,#0xf94a
0eb4f8  mov r1,#0xf95a
0eb4fc  mov r4,#0x8
0eb4fe  LAB_0eb4fe: mov [-r0],r6
0eb500  mov [-r1],r5
0eb502  add r4,0xff1e
0eb506  jmpr cc_NE,0x0eb4fe
0eb508  LAB_0eb508: mov 0xf934,r3
0eb50c  LAB_0eb50c: jb 0xfda4.0xd,0x0eb516
0eb510  bfldh 0xff52,#0x70,#0x10
0eb514  jmpr cc_UC,0x0eb51a
0eb516  LAB_0eb516: bfldh 0xff52,#0x70,#0x20
0eb51a  LAB_0eb51a: bclr 0xff7e.0x7
0eb51c  LAB_0eb51c: pop 0xfe10
0eb51e  reti
*/
