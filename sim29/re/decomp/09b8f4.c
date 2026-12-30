// thr_cutoff_flag_5ms @ 09b8f4  (14 bytes)

/* 5 ms (task 0x1D): on active PID pass mirrors v_mon_state_flags.4 (0xFD5A.4) -> 0xFD0E.9 */

void thr_cutoff_flag_5ms(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = v_thr_misf_flags;
  if (((uVar1 & 0x20) == 0) || (uVar1 = v_thr_misf_flags, (uVar1 & 0x40) == 0)) {
    uVar2 = v_thr_misf_flags;
    uVar3 = v_mon_state_flags;
    uVar1 = v_thr_misf_flags;
    v_thr_misf_flags = uVar1 & 0xfdff | ((uVar3 & 0x10) >> 4) << 9;
  }
  return;
}


/* ---- disassembly ----
09b8f4  jnb 0xfd0e.0x5,0x09b8fc
09b8f8  jb 0xfd0e.0x6,0x09b900
09b8fc  LAB_09b8fc: bmov 0xfd0e.0x9,0xfd5a.0x4
09b900  LAB_09b900: rets
*/
