// can_netcfg_write_flash @ 0b269a  (26 bytes)

/* Stores the list of fitted CAN modules (0xC7AA/0xC7AB, 2 bytes) in the adaptation flash at +0xA2
   (0b269a). Called by nvm_store_all 0df93c */

void can_netcfg_write_flash(void)

{
  nvm_flash_write(v_nvm_blk_base + 0xa2,v_nvm_blk_base_hi + (ushort)(0xff5d < v_nvm_blk_base),0xc7aa
                  ,2);
  return;
}


/* ---- disassembly ----
0b269a  mov r12,0xe76e
0b269e  mov r13,0xe770
0b26a2  add r12,#0xa2
0b26a6  addc r13,#0x0
0b26a8  mov r14,#0xc7aa
0b26ac  mov r15,#0x2
0b26ae  calls 0x0dfa30
0b26b2  rets
*/
