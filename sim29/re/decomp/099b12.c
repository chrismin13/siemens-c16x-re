// nvm_vid_overlay_check @ 099b12  (10 bytes)

/* Conditional wrapper (called by 099b1c, 0ddf18): if 0xFDAA.4 set, calls nvm_vid_flash_to_ram
   099c20 */

void nvm_vid_overlay_check(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fdaa;
  if ((uVar1 & 0x10) != 0) {
    nvm_vid_flash_to_ram();
  }
  return;
}


/* ---- disassembly ----
099b12  jnb 0xfdaa.0x4,0x099b1a
099b16  calls 0x099c20
099b1a  LAB_099b1a: rets
*/
