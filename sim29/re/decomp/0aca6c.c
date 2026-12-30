// io_fpump_dtc_boot_chk @ 0aca6c  (22 bytes)

/* Boot init: latches active DTC 0x5D (0x926BE) bit 8 into 0xFD30.1 */

ushort io_fpump_dtc_boot_chk(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_eng_state_flags;
  uVar3 = PSW;
  uVar2 = v_eng_state_flags;
  v_eng_state_flags = uVar2 & 0xfffd | ((uVar3 & 0x40) >> 6) << 1;
  return *(ushort *)((uint3)((ushort)PTR_DAT_0926be & 0x3fff) + 0xf0000) >> 8 & 1;
}


/* ---- disassembly ----
0aca6c  mov r4,0x66be
0aca70  mov r5,[r4]
0aca72  shr r5,#0x8
0aca74  and r5,#0x1
0aca76  cmp r5,#0x0
0aca78  bmovn 0xff10.0x6,0xff10.0x3
0aca7c  bmov 0xfd30.0x1,0xff10.0x6
0aca80  rets
*/
