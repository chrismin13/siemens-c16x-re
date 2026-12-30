// io_main_rly_kl15_init @ 0a09c4  (22 bytes)

/* KL15-on init (0ddb62): refreshes main-relay early-drop fault flag 0xFD20.3 from DTC 0x21
   (0x92466) */

ushort io_main_rly_kl15_init(void)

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
  DAT_00fd20 = uVar2 & 0xfff7 | ((uVar3 & 0x40) >> 6) << 3;
  return *(ushort *)((uint3)((ushort)PTR_DAT_092466 & 0x3fff) + 0xf0000) >> 8 & 1;
}


/* ---- disassembly ----
0a09c4  mov r4,0x6466
0a09c8  mov r5,[r4]
0a09ca  shr r5,#0x8
0a09cc  and r5,#0x1
0a09ce  cmp r5,#0x0
0a09d0  bmovn 0xff10.0x6,0xff10.0x3
0a09d4  bmov 0xfd20.0x3,0xff10.0x6
0a09d8  rets
*/
