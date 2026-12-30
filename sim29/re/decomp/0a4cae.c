// ccp_far_to_dpp_ptr @ 0a4cae  (86 bytes)

/* Converts 24-bit physical address (R13:R12) to 16-bit DPP-relative pointer by matching against
   DPP0..DPP3 (0xFE00..0xFE06), returning 0 if unmapped */

ushort ccp_far_to_dpp_ptr(ushort param_1,short param_2)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = param_2 << 2 | param_1 >> 0xe;
  param_1 = param_1 & 0x3fff;
  uVar2 = DPP0;
  if (uVar1 != uVar2) {
    uVar2 = DPP1;
    if (uVar1 == uVar2) {
      param_1 = param_1 | 0x4000;
    }
    else {
      uVar2 = DPP2;
      if (uVar1 == uVar2) {
        param_1 = param_1 | 0x8000;
      }
      else {
        uVar2 = DPP3;
        if (uVar1 == uVar2) {
          param_1 = param_1 | 0xc000;
        }
        else {
          param_1 = 0;
        }
      }
    }
  }
  return param_1;
}


/* ---- disassembly ----
0a4cae  mov [-r0],r13
0a4cb0  mov [-r0],r12
0a4cb2  mov [-r0],r9
0a4cb4  mov [-r0],r8
0a4cb6  mov r9,[r0+#0x4]
0a4cba  mov r8,[r0+#0x6]
0a4cbe  shl r8,#0x2
0a4cc0  mov r4,#0xc000
0a4cc4  and r4,r9
0a4cc6  rol r4,#0x2
0a4cc8  or r8,r4
0a4cca  and r9,#0x3fff
0a4cce  cmp r8,0xfe00
0a4cd2  jmpr cc_EQ,0x0a4cfa
0a4cd4  cmp r8,0xfe02
0a4cd8  jmpr cc_EQ,0x0a4cf2
0a4cda  cmp r8,0xfe04
0a4cde  jmpr cc_EQ,0x0a4cec
0a4ce0  cmp r8,0xfe06
0a4ce4  jmpr cc_NE,0x0a4cf8
0a4ce6  or r9,#0xc000
0a4cea  jmpr cc_UC,0x0a4cfa
0a4cec  LAB_0a4cec: or r9,#0x8000
0a4cf0  jmpr cc_UC,0x0a4cfa
0a4cf2  LAB_0a4cf2: or r9,#0x4000
0a4cf6  jmpr cc_UC,0x0a4cfa
0a4cf8  LAB_0a4cf8: mov r9,#0x0
0a4cfa  LAB_0a4cfa: mov r4,r9
0a4cfc  mov r8,[r0+]
0a4cfe  mov r9,[r0+]
0a4d00  add r0,#0x4
0a4d02  rets
*/
