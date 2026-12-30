// sys_ram_blk_csum_check @ 09acec  (22 bytes)

/* Checks byte sum of 0xE780..0xE79F (09add2) + v_ram_blk_csum (0xE776) == 0x539C; sets PSW.C=1 on
   mismatch */

void sys_ram_blk_csum_check(void)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  
  sVar3 = sys_ram_blk_sum();
  sVar1 = v_ram_blk_csum;
  if (sVar3 + sVar1 != 0x539c) {
    uVar2 = PSW;
    PSW = uVar2 | 0x40;
    return;
  }
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf;
  return;
}


/* ---- disassembly ----
09acec  calls 0x09add2
09acf0  add r4,0xe776
09acf4  cmp r4,#0x539c
09acf8  jmpr cc_NE,0x09acfe
09acfa  bclr 0xff10.0x6
09acfc  rets
09acfe  LAB_09acfe: bset 0xff10.0x6
09ad00  rets
*/
