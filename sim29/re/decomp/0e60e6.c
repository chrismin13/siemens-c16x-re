// nvm_eeprom_write_word @ 0e60e6  (42 bytes)

/* Microwire 93C86 SPI EEPROM 16-bit WRITE: checks addr R12 < 0x400 (halts on overflow), builds cmd
   0x1400|R12 in 0xFB4A, data R13 in 0xFB4C, sets 0xFDBC.8 and kicks SSCTIC */

void nvm_eeprom_write_word(ushort param_1,undefined2 param_2)

{
  ushort uVar1;
  
  if (0x3ff < param_1) {
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  DAT_00fb4a = param_1 | 0x1400;
  DAT_00fb4c = param_2;
  uVar1 = v_ssc_job_flags;
  v_ssc_job_flags = uVar1 & 0xfffe;
  uVar1 = DAT_00fdaa;
  DAT_00fdaa = uVar1 | 0x80;
  uVar1 = DAT_00fdaa;
  DAT_00fdaa = uVar1 | 0x40;
  uVar1 = v_ssc_job_flags;
  v_ssc_job_flags = uVar1 | 0x100;
  __atomic(2);
  uVar1 = DAT_00fd98;
  if ((uVar1 & 0x800) == 0) {
    uVar1 = SSCTIC;
    SSCTIC = uVar1 & 0xff3f | 0xc0;
  }
  return;
}


/* ---- disassembly ----
0e60e6  cmp r12,#0x400
0e60ea  jmpr cc_C,0x0e60ee
0e60ec  LAB_0e60ec: jmpr cc_UC,0x0e60ec
0e60ee  LAB_0e60ee: mov r4,#0x1400
0e60f2  or r4,r12
0e60f4  mov 0xfb4a,r4
0e60f8  mov 0xfb4c,r13
0e60fc  bclr 0xfdbc.0x0
0e60fe  bset 0xfdaa.0x7
0e6100  bset 0xfdaa.0x6
0e6102  bset 0xfdbc.0x8
0e6104  atomic #0x2
0e6106  jb 0xfd98.0xb,0x0e610e
0e610a  bfldl 0xff72,#0xc0,#0xc0
0e610e  LAB_0e610e: rets
*/
