// lib_rt_near_to_huge_ptr @ 0df5d4  (22 bytes)

/* Tasking C166 runtime converts 16-bit near pointer R4 via DPP table (0xFE00) to huge pointer R5:R4
    */

undefined4 lib_rt_near_to_huge_ptr(void)

{
  ushort uVar1;
  ushort in_r4;
  
  uVar1 = *(ushort *)((uint3)((in_r4 >> 0xe) << 1) + 0xfe00);
  return CONCAT22(uVar1 >> 2,in_r4 & 0x3fff | (uVar1 & 1) << 0xe | ((uVar1 & 2) >> 1) << 0xf);
}


/* ---- disassembly ----
0df5d4  mov r5,r4
0df5d6  shr r5,#0xe
0df5d8  shl r5,#0x1
0df5da  mov r5,[r5+#0xfe00]
0df5de  bmov r4.0xe,r5.0x0
0df5e2  bmov r4.0xf,r5.0x1
0df5e6  shr r5,#0x2
0df5e8  rets
*/
