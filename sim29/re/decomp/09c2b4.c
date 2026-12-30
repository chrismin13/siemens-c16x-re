// drv_clutch_sw_boot_b @ 09c2b4  (22 bytes)

/* Boot init (0dd90c): reads DTC 0x17 (P0704) status bit 8 from 0x92402 and initializes 0xFD12.12 */

ushort drv_clutch_sw_boot_b(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_obd_byp_clutch_flags;
  uVar3 = PSW;
  uVar2 = v_obd_byp_clutch_flags;
  v_obd_byp_clutch_flags = uVar2 & 0xefff | ((uVar3 & 0x40) >> 6) << 0xc;
  return *(ushort *)((uint3)((ushort)PTR_DAT_092402 & 0x3fff) + 0xf0000) >> 8 & 1;
}


/* ---- disassembly ----
09c2b4  mov r4,0x6402
09c2b8  mov r5,[r4]
09c2ba  shr r5,#0x8
09c2bc  and r5,#0x1
09c2be  cmp r5,#0x0
09c2c0  bmovn 0xff10.0x6,0xff10.0x3
09c2c4  bmov 0xfd12.0xc,0xff10.0x6
09c2c8  rets
*/
