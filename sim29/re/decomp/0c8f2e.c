// air_maf_ref_select @ 0c8f2e  (26 bytes)

/* Segment (0c7c3e): selects filtered MAF 0xD0E6 (when PI enabled 0xFD4E.11) or tracks lagged
   modelled flow 0xD08A -> 0xD0DA/0xD0DC */

void air_maf_ref_select(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = v_air_flags;
  if ((uVar1 & 0x800) == 0) {
    uVar2 = v_air_thr_flow_lag;
  }
  else {
    uVar2 = v_air_maf_filt;
  }
  v_air_maf_pi_ref = uVar2;
  DAT_00d0dc = uVar2;
  return;
}


/* ---- disassembly ----
0c8f2e  jnb 0xfd4e.0xb,0x0c8f38
0c8f32  mov r12,0xd0e6
0c8f36  jmpr cc_UC,0x0c8f3c
0c8f38  LAB_0c8f38: mov r12,0xd08a
0c8f3c  LAB_0c8f3c: mov 0xd0da,r12
0c8f40  mov r4,r12
0c8f42  mov 0xd0dc,r4
0c8f46  rets
*/
