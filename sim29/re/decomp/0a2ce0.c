// kwp_b1_c905_inj_cut @ 0a2ce0  (118 bytes)

/* KWP $B1 sub-ID 0xC905 handler (table 0x9180C[7]): toggles individual cylinder (0..3) injector cut
   test via 0ad386(0/1, 0x18, cyl) tracked in mask 0xE091 */

void kwp_b1_c905_inj_cut(void)

{
  ushort uVar1;
  byte bVar2;
  char cVar3;
  
  uVar1 = v_kwp_buf_ptr;
  if (*(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) < 4) {
    bVar2 = v_kwp_inj_cut_mask;
    if ((bVar2 >> (ushort)*(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000) & 1) == 0) {
      cVar3 = diag_io_ctrl_svc(0,0x18,*(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000));
      uVar1 = v_kwp_buf_ptr;
      bVar2 = v_kwp_inj_cut_mask;
      v_kwp_inj_cut_mask = bVar2 | (byte)(1 << (ushort)*(byte *)((uint3)(uVar1 & 0x3fff) + 0xf0000))
      ;
    }
    else {
      uVar1 = v_kwp_buf_ptr;
      cVar3 = diag_io_ctrl_svc(1,0x18,*(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000));
      v_kwp_inj_cut_mask = 0;
    }
    if (cVar3 == '\x03') {
      v_kwp_nrc = 0;
    }
    else {
      v_kwp_nrc = 0x22;
    }
  }
  else {
    v_kwp_nrc = 0x22;
  }
  return;
}


/* ---- disassembly ----
0a2ce0  mov [-r0],r6
0a2ce2  mov r4,0xc0f6
0a2ce6  movb RL5,[r4]
0a2ce8  cmpb RL5,#0x4
0a2cea  jmpr cc_NC,0x0a2d4a
0a2cec  movb RL5,[r4]
0a2cee  movbz r5,RL5
0a2cf0  movbz r2,0xe091
0a2cf4  shr r2,r5
0a2cf6  andb RL2,#0x1
0a2cf8  cmpb RL2,#0x0
0a2cfa  jmpr cc_NE,0x0a2d1e
0a2cfc  mov r12,#0x0
0a2cfe  mov r13,#0x18
0a2d02  movb RL5,[r4]
0a2d04  movbz r14,RL5
0a2d06  calls 0x0ad386
0a2d0a  movb RL6,RL4
0a2d0c  mov r4,0xc0f6
0a2d10  movb RL5,[r4]
0a2d12  movbz r5,RL5
0a2d14  mov r2,#0x1
0a2d16  shl r2,r5
0a2d18  orb 0xe091,RL2
0a2d1c  jmpr cc_UC,0x0a2d36
0a2d1e  LAB_0a2d1e: mov r12,#0x1
0a2d20  mov r13,#0x18
0a2d24  mov r4,0xc0f6
0a2d28  movb RL5,[r4]
0a2d2a  movbz r14,RL5
0a2d2c  calls 0x0ad386
0a2d30  movb RL6,RL4
0a2d32  movb 0xe091,0xff1c
0a2d36  LAB_0a2d36: cmpb RL6,#0x3
0a2d38  jmpr cc_NE,0x0a2d40
0a2d3a  movb 0xc061,0xff1c
0a2d3e  jmpr cc_UC,0x0a2d52
0a2d40  LAB_0a2d40: movb RL4,#0x22
0a2d44  movb 0xc061,RL4
0a2d48  jmpr cc_UC,0x0a2d52
0a2d4a  LAB_0a2d4a: movb RL4,#0x22
0a2d4e  movb 0xc061,RL4
0a2d52  LAB_0a2d52: mov r6,[r0+]
0a2d54  rets
*/
