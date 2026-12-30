// lam_o2_dn_ready_rst_100ms @ 0c682c  (22 bytes)

/* 100 ms (0d29d4): clears downstream O2 debounce counter 0xE24C & 0xFD4A.13 if 0xFD4A.14 set while
   unready */

void lam_o2_dn_ready_rst_100ms(void)

{
  ushort uVar1;
  
  uVar1 = v_lam_flags_a;
  if (((uVar1 & 0x4000) != 0) && (uVar1 = DAT_00cede, (uVar1 & 1) == 0)) {
    DAT_00e24c = 0;
    uVar1 = v_lam_flags_a;
    v_lam_flags_a = uVar1 & 0xdfff;
  }
  return;
}


/* ---- disassembly ----
0c682c  jnb 0xfd4a.0xe,0x0c6840
0c6830  mov r4,0xcede
0c6834  and r4,#0x1
0c6836  cmp r4,#0x0
0c6838  jmpr cc_NE,0x0c6840
0c683a  movb 0xe24c,0xff1c
0c683e  bclr 0xfd4a.0xd
0c6840  LAB_0c6840: rets
*/
