// brk_sw_diag_boot_init @ 0a0396  (30 bytes)

/* Boot init (0dd90c): sets decel metric 0xF3CC=0xAF (0 m/s^2 offset) and refreshes brake-switch
   fault flag 0xFD1E.7 from DTC 0x04 (0x92344) */

ushort brk_sw_diag_boot_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  v_brk_diag_decel = 0xaf;
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_eng_thst_flags;
  uVar3 = PSW;
  uVar2 = v_eng_thst_flags;
  v_eng_thst_flags = uVar2 & 0xff7f | ((uVar3 & 0x40) >> 6) << 7;
  return *(ushort *)((uint3)((ushort)PTR_DAT_092344 & 0x3fff) + 0xf0000) >> 8 & 1;
}


/* ---- disassembly ----
0a0396  movb RL4,#0xaf
0a039a  movb 0xf3cc,RL4
0a039e  mov r4,0x6344
0a03a2  mov r5,[r4]
0a03a4  shr r5,#0x8
0a03a6  and r5,#0x1
0a03a8  cmp r5,#0x0
0a03aa  bmovn 0xff10.0x6,0xff10.0x3
0a03ae  bmov 0xfd1e.0x7,0xff10.0x6
0a03b2  rets
*/
