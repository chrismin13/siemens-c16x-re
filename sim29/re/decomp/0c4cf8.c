// lam_dfco_enrich_calc @ 0c4cf8  (32 bytes)

/* 10 ms (0d3c3a): computes DFCO/overrun recovery lambda offset 0xD020 from ECT curve 0x93300
   (0xFAA84) when 0xFD3E.6 active */

void lam_dfco_enrich_calc(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  uVar2 = v_eng_state_flags;
  if ((uVar2 & 0x8000) != 0) {
    uVar2 = v_inj_cut_flags;
    if ((uVar2 & 0x40) == 0) {
      v_lam_dfco_enrich = 0;
      return;
    }
    uVar1 = v_ect;
    uVar3 = lib_map1d_u16_x8(0x7300,uVar1);
    v_lam_dfco_enrich = uVar3;
  }
  return;
}


/* ---- disassembly ----
0c4cf8  jnb 0xfd30.0xf,0x0c4d16
0c4cfc  jb 0xfd3e.0x6,0x0c4d06
0c4d00  mov 0xd020,0xff1c
0c4d04  rets
0c4d06  LAB_0c4d06: mov r12,#0x7300
0c4d0a  movbz r13,0xe30e
0c4d0e  calls 0x09808a
0c4d12  mov 0xd020,r4
0c4d16  LAB_0c4d16: rets
*/
