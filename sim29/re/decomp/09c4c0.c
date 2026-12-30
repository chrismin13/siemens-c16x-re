// cool_byp_diag_boot_init @ 09c4c0  (22 bytes)

/* Boot init (0dd90c): reads DTC 0x59 (P2680/P2678) status bit 8 from 0x92696 and initializes
   0xFD14.3 */

ushort cool_byp_diag_boot_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_tq_revlim_ac_flags;
  uVar3 = PSW;
  uVar2 = v_tq_revlim_ac_flags;
  v_tq_revlim_ac_flags = uVar2 & 0xfff7 | ((uVar3 & 0x40) >> 6) << 3;
  return *(ushort *)((uint3)((ushort)PTR_DAT_092696 & 0x3fff) + 0xf0000) >> 8 & 1;
}


/* ---- disassembly ----
09c4c0  mov r4,0x6696
09c4c4  mov r5,[r4]
09c4c6  shr r5,#0x8
09c4c8  and r5,#0x1
09c4ca  cmp r5,#0x0
09c4cc  bmovn 0xff10.0x6,0xff10.0x3
09c4d0  bmov 0xfd14.0x3,0xff10.0x6
09c4d4  rets
*/
