// ac_press_diag_boot_init @ 0a4d0e  (22 bytes)

/* Boot init (0dd90c): copies A/C pressure sensor DTC status word *(0x92326) (0xC452) bit 8 into
   v_mon_flags_fd22.3 (ACPS fault) */

ushort ac_press_diag_boot_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_mon_flags_fd22;
  uVar3 = PSW;
  uVar2 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar2 & 0xfff7 | ((uVar3 & 0x40) >> 6) << 3;
  return *(ushort *)((uint3)(DAT_092326 & 0x3fff) + 0xf0000) >> 8 & 1;
}


/* ---- disassembly ----
0a4d0e  mov r4,0x6326
0a4d12  mov r5,[r4]
0a4d14  shr r5,#0x8
0a4d16  and r5,#0x1
0a4d18  cmp r5,#0x0
0a4d1a  bmovn 0xff10.0x6,0xff10.0x3
0a4d1e  bmov 0xfd22.0x3,0xff10.0x6
0a4d22  rets
*/
