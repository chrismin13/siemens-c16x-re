// thr_stop_settle_init @ 0d6076  (122 bytes)

/* Helper (0d5212): arms TPS1/TPS2 stop-settle tolerance window (param +/- 0xF212E), settle passes
   0xF1E50, timeout 0xF1E9D */

void thr_stop_settle_init(short param_1,short param_2)

{
  ushort uVar1;
  undefined2 uVar2;
  
  DAT_00f404 = DAT_0f1e50;
  DAT_00f405 = DAT_0f1e50;
  DAT_00f403 = DAT_0f1e9d;
  DAT_00d30a = DAT_0f212e + param_1;
  if (0x3ff < (ushort)(DAT_0f212e + param_1)) {
    DAT_00d30a = 0x3ff;
  }
  DAT_00d30e = DAT_0f212e + param_2;
  if (0x3ff < (ushort)(DAT_0f212e + param_2)) {
    DAT_00d30e = 0x3ff;
  }
  uVar2 = lib_sub_sat_u16(param_1,DAT_0f212e);
  DAT_00d30c = uVar2;
  uVar2 = lib_sub_sat_u16(param_2,DAT_0f212e);
  DAT_00d310 = uVar2;
  uVar1 = DAT_00fd78;
  DAT_00fd78 = uVar1 | 0x200;
  uVar1 = DAT_00fd7a;
  DAT_00fd7a = uVar1 & 0xbfff;
  DAT_00f402 = 0;
  return;
}


/* ---- disassembly ----
0d6076  mov [-r0],r9
0d6078  mov [-r0],r8
0d607a  mov r8,r13
0d607c  mov r9,r12
0d607e  movb RL4,0x1e50
0d6082  movb 0xf404,RL4
0d6086  movb RL5,0x1e50
0d608a  movb 0xf405,RL5
0d608e  movb RL3,0x1e9d
0d6092  movb 0xf403,RL3
0d6096  mov r4,0x212e
0d609a  add r4,r9
0d609c  mov 0xd30a,r4
0d60a0  cmp r4,#0x3ff
0d60a4  jmpr cc_ULE,0x0d60ae
0d60a6  mov r5,#0x3ff
0d60aa  mov 0xd30a,r5
0d60ae  LAB_0d60ae: mov r4,0x212e
0d60b2  add r4,r8
0d60b4  mov 0xd30e,r4
0d60b8  cmp r4,#0x3ff
0d60bc  jmpr cc_ULE,0x0d60c6
0d60be  mov r5,#0x3ff
0d60c2  mov 0xd30e,r5
0d60c6  LAB_0d60c6: mov r12,r9
0d60c8  mov r13,0x212e
0d60cc  calls 0x09909e
0d60d0  mov 0xd30c,r4
0d60d4  mov r12,r8
0d60d6  mov r13,0x212e
0d60da  calls 0x09909e
0d60de  mov 0xd310,r4
0d60e2  bset 0xfd78.0x9
0d60e4  bclr 0xfd7a.0xe
0d60e6  movb 0xf402,0xff1c
0d60ea  mov r8,[r0+]
0d60ec  mov r9,[r0+]
0d60ee  rets
*/
