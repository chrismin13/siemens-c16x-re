// obd_scale_u16_u8_unused @ 0cb73a  (24 bytes)

/* [unused] No caller and no pointer in the program. X*16384/65536 = X/4, at most 255 */

ushort obd_scale_u16_u8_unused(void)

{
  ushort uVar1;
  
  uVar1 = lib_mul_u16_shr16(0x4000);
  if (0xff < uVar1) {
    uVar1 = 0xff;
  }
  return uVar1;
}


/* ---- disassembly ----
0cb73a  mov r13,#0x4000
0cb73e  calls 0x0a4b74
0cb742  mov r12,r4
0cb744  cmp r12,#0xff
0cb748  jmpr cc_ULE,0x0cb74e
0cb74a  mov r12,#0xff
0cb74e  LAB_0cb74e: mov r4,r12
0cb750  rets
*/
