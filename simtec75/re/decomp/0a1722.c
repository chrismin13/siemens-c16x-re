// io_spi_isr_cc20 @ 0a1722  (40 bytes)

/* Bus manager for the SPI chips; runs as interrupt CC20, triggered by software. If a transfer is
   running (FD92.12) or FDEA & F90A holds no request it ends. Otherwise it takes the highest
   request, sets FD92.12 and jumps through table 0x936CA (0a1740) to the start code of the knock
   chip, the monitoring chip, output driver A or B. The end of a transfer goes through 0x936D2
   (0a18dc), an error through 0x936DA (0a1a28) */

void io_spi_isr_cc20(void)

{
  ushort uVar1;
  short sVar2;
  
  if ((!(bool)(((byte)(DAT_00fd92 >> 8) & 0x10) >> 4)) &&
     (uVar1 = v_spi_req & v_spi_dev_mask, uVar1 != 0)) {
    sVar2 = 0;
    if (uVar1 != 0) {
      sVar2 = LZCOUNT(uVar1);
    }
    DAT_00fd92 = DAT_00fd92 | 0x1000;
                    /* WARNING: Could not recover jumptable at 0x0a1744. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((uint3)*(ushort *)((uint3)(ushort)(sVar2 * 2) + 0x936ca) | 0xa0000))();
    return;
  }
  return;
}


/* ---- disassembly ----
0a1722  scxt 0xfe10,#0xf31a
0a1726  bcmp 0xfd92.0xc,0xfd92.0xc
0a172a  jmpa cc_C,0x0a18d8
0a172e  mov r0,0xfdea
0a1732  and r0,0xf90a
0a1736  jmpa cc_EQ,0x0a18d8
0a173a  prior r5,r0
0a173c  add r5,r5
0a173e  bset 0xfd92.0xc
0a1740  mov r0,[r5+#0xb6ca]
0a1744  jmpi cc_UC,[r0]
0a18d8  LAB_0a18d8: pop 0xfe10
0a18da  reti
*/
