// obd_mode04_cond_chk @ 0c000c  (12 bytes)

/* Called by obd_mode04_clear_dtcs (0bda08): returns 1 if 0xFDFE.4 is clear (clear-DTCs allowed) */

ushort obd_mode04_cond_chk(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort in_r4;
  
  uVar2 = PSW;
  uVar1 = v_imm_sec_flags;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 0x10) >> 4 ^ 1) << 6;
  uVar1 = PSW;
  return in_r4 & 0xff00 | (uVar1 & 0x40) >> 6;
}


/* ---- disassembly ----
0c000c  bmovn 0xff10.0x6,0xfdfe.0x4
0c0010  movb RL4,#0x0
0c0012  bmov r4.0x0,0xff10.0x6
0c0016  rets
*/
