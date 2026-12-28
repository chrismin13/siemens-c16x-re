// FUN_09fac2 @ 09fac2  (34 bytes)

void FUN_09fac2(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00c2ae;
  if (4 < uVar1) {
    DAT_00c2ae = 0;
    uVar1 = DAT_00fdf2;
    DAT_00fdf2 = uVar1 & 0x7fff;
    uVar1 = DAT_00fdf4;
    DAT_00fdf4 = uVar1 & 0xfffe;
    uVar1 = DAT_00fdf4;
    DAT_00fdf4 = uVar1 & 0xfffd;
    uVar1 = DAT_00fdf4;
    DAT_00fdf4 = uVar1 & 0xfffb;
    return;
  }
                    /* WARNING: Could not emulate address calculation at 0x09fad2 */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)(uVar1 * 2 + 0x529e & 0x3fff) | 0x90000))();
  return;
}


/* ---- disassembly ----
09fac2  mov r4,0xc2ae
09fac6  cmp r4,#0x4
09fac8  jmpa cc_UGT,0x09fc18
09facc  shl r4,#0x1
09face  add r4,#0x529e
09fad2  mov r4,[r4]
09fad4  jmpi cc_UC,[r4]
09fc18  LAB_09fc18: mov 0xc2ae,0xff1c
09fc1c  bclr 0xfdf2.0xf
09fc1e  bclr 0xfdf4.0x0
09fc20  bclr 0xfdf4.0x1
09fc22  bclr 0xfdf4.0x2
09fc24  rets
*/
