// cam_crk_diag_kl15_init @ 0a0d32  (22 bytes)

/* KL15-on init (0ddb62): refreshes intake cam fault flag 0xFD20.7 from DTC 0x08 (0x9236C) */

ushort cam_crk_diag_kl15_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = DAT_00fd20;
  uVar3 = PSW;
  uVar2 = DAT_00fd20;
  DAT_00fd20 = uVar2 & 0xff7f | ((uVar3 & 0x40) >> 6) << 7;
  return *(ushort *)((uint3)((ushort)PTR_DAT_09236c & 0x3fff) + 0xf0000) >> 8 & 1;
}


/* ---- disassembly ----
0a0d32  mov r4,0x636c
0a0d36  mov r5,[r4]
0a0d38  shr r5,#0x8
0a0d3a  and r5,#0x1
0a0d3c  cmp r5,#0x0
0a0d3e  bmovn 0xff10.0x6,0xff10.0x3
0a0d42  bmov 0xfd20.0x7,0xff10.0x6
0a0d46  rets
*/
