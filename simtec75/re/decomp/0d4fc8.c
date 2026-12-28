// diag_adapt_value_store @ 0d4fc8  (120 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Learns where the cam wheel stands against the crank wheel. With cam state D3EA = 4 and no
   crank/cam sensor fault (ids 1, 2) it stores the measured cam edge in 1/16 tooth (CD3F x 16 +
   F738/F73A) in E6DE, or E6E0 for the second edge (FD8C.8), and rounded to whole teeth in
   CD40/CD41, which the sync code uses (09c68x). Kept in the ECU memory (+0x4AE/+0x4AF). Called from
   0b3092 */

void diag_adapt_value_store(void)

{
  ushort uVar1;
  ushort uVar2;
  
  if ((((v_cam_ctrl_state == 4) && ((v_crk_flags & 0x80) != 0)) && (_v_crk_sync_err == 0)) &&
     ((uVar2 = obd_fault_get_entry_ptr(1), *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) == '\0' &&
      (uVar2 = obd_fault_get_entry_ptr(2), *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) == '\0'))))
  {
    uVar2 = lib_div_shl16_rnd_sat(v_camin_edge_ofs,DAT_00f73a);
    uVar2 = (ushort)v_camin_edge_tooth * 0x10 + (uVar2 >> 0xc);
    uVar1 = uVar2;
    if ((v_crk_flags & 0x100) == 0) {
      DAT_00e6de = uVar2;
      uVar1 = DAT_00e6e0;
    }
    DAT_00e6e0 = uVar1;
    if (8 < (uVar2 & 0xf)) {
      uVar2 = uVar2 + 0x10;
    }
    if ((v_crk_flags & 0x100) != 0) {
      DAT_00cd41 = (char)(uVar2 >> 4);
      return;
    }
    DAT_00cd40 = (undefined1)(uVar2 >> 4);
  }
  return;
}


/* ---- disassembly ----
0d4fc8  mov r12,0xd3ea
0d4fcc  cmp r12,#0x4
0d4fce  jmpa cc_NE,0x0d503e
0d4fd2  jnb 0xfd8c.0x7,0x0d503e
0d4fd6  mov r13,0xf750
0d4fda  cmp r13,#0x0
0d4fdc  jmpr cc_NE,0x0d503e
0d4fde  mov r12,#0x1
0d4fe0  calls 0x0b7484
0d4fe4  movb RL1,[r4]
0d4fe6  jmpr cc_NE,0x0d503e
0d4fe8  mov r12,#0x2
0d4fea  calls 0x0b7484
0d4fee  movb RL1,[r4]
0d4ff0  jmpr cc_NE,0x0d503e
0d4ff2  mov r12,0xf738
0d4ff6  mov r13,0xf73a
0d4ffa  calls 0x0a4504
0d4ffe  shr r4,#0xc
0d5000  movbz r13,0xcd3f
0d5004  shl r13,#0x4
0d5006  add r13,r4
0d5008  mov r12,r13
0d500a  jnb 0xfd8c.0x8,0x0d5014
0d500e  mov 0xe6e0,r12
0d5012  jmpr cc_UC,0x0d5018
0d5014  LAB_0d5014: mov 0xe6de,r12
0d5018  LAB_0d5018: mov r13,r12
0d501a  and r13,#0xf
0d501e  cmp r13,#0x8
0d5022  jmpr cc_ULE,0x0d5028
0d5024  add r12,#0x10
0d5028  LAB_0d5028: jnb 0xfd8c.0x8,0x0d5036
0d502c  shr r12,#0x4
0d502e  mov r1,r12
0d5030  movb 0xcd41,RL1
0d5034  rets
0d5036  LAB_0d5036: shr r12,#0x4
0d5038  mov r1,r12
0d503a  movb 0xcd40,RL1
0d503e  LAB_0d503e: rets
*/
