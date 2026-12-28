// knk_spi_check @ 09b0ee  (36 bytes)

/* Checks that the settings really reached the knock chip. If the last message is still waiting it
   sets the chip fault FD94.14, which makes knock control apply its safety retard and stop learning.
   The first good message after power-up clears the fault; a later fault then stays until the next
   power-up. Called from io_odrv_cyclic; bits FD96.0/.1 */

void knk_spi_check(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_status;
  if (((v_spi_req & 0x80) == 0) && ((v_mon_status & 0x8000) == 0)) {
    uVar1 = v_sys_flags;
    if (((v_sys_flags & 1) == 0) && (uVar1 = v_sys_flags | 1, (v_sys_flags & 2) == 0)) {
      v_mon_status = v_mon_status & 0xbfff;
      uVar1 = v_sys_flags | 3;
    }
    v_sys_flags = uVar1;
    return;
  }
  v_sys_flags = v_sys_flags & 0xfffe;
  v_mon_status = v_mon_status | 0x4000;
  PSW = PSW & 0xffbf | (uVar1 >> 0xf) << 6;
  v_spi_req = v_spi_req & 0xff7f;
  return;
}


/* ---- disassembly ----
09b0ee  jb 0xfdea.0x7,0x09b0f6
09b0f2  jnb 0xfd94.0xf,0x09b102
09b0f6  LAB_09b0f6: bclr 0xfd96.0x0
09b0f8  bset 0xfd94.0xe
09b0fa  bmov 0xff10.0x6,0xfd94.0xf
09b0fe  bclr 0xfdea.0x7
09b100  rets
09b102  LAB_09b102: jb 0xfd96.0x0,0x09b110
09b106  bset 0xfd96.0x0
09b108  jb 0xfd96.0x1,0x09b110
09b10c  bset 0xfd96.0x1
09b10e  bclr 0xfd94.0xe
09b110  LAB_09b110: rets
*/
