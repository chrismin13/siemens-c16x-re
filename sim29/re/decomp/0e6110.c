// nvm_eeprom_read_word @ 0e6110  (44 bytes)

/* Microwire 93C86 SPI EEPROM 16-bit READ: checks addr R12 < 0x400, builds cmd 0x1800|R12 in 0xFB4A,
   sets 0xFDAA.5/6 and 0xFDBC.8, kicks SSCTIC (result returns in 0xFB48) */

void nvm_eeprom_read_word(ushort param_1)

{
  ushort uVar1;
  
  if (0x3ff < param_1) {
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  DAT_00fb4a = param_1 | 0x1800;
  DAT_00fb4c = 0;
  uVar1 = DAT_00fdaa;
  DAT_00fdaa = uVar1 | 0x20;
  uVar1 = v_ssc_job_flags;
  v_ssc_job_flags = uVar1 & 0xfffe;
  uVar1 = DAT_00fdaa;
  DAT_00fdaa = uVar1 & 0xff7f;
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
0e6110  cmp r12,#0x400
0e6114  jmpr cc_C,0x0e6118
0e6116  LAB_0e6116: jmpr cc_UC,0x0e6116
0e6118  LAB_0e6118: mov r4,#0x1800
0e611c  or r4,r12
0e611e  mov 0xfb4a,r4
0e6122  mov 0xfb4c,0xff1c
0e6126  bset 0xfdaa.0x5
0e6128  bclr 0xfdbc.0x0
0e612a  bclr 0xfdaa.0x7
0e612c  bset 0xfdaa.0x6
0e612e  bset 0xfdbc.0x8
0e6130  atomic #0x2
0e6132  jb 0xfd98.0xb,0x0e613a
0e6136  bfldl 0xff72,#0xc0,#0xc0
0e613a  LAB_0e613a: rets
*/
