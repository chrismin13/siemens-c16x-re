// crk_trap60_reset @ 09dde4  (22 bytes)

/* TRAP #0x60 (crank bank): angle ISR resume address R4 = 0xCB34 (sync search) or 0xD3C8 (cam-only
   sync) when FD8E.2 */

undefined2 crk_trap60_reset(void)

{
  undefined2 uVar1;
  
  if ((v_crk_flags2 & 4) == 0) {
    uVar1 = 0xcb34;
  }
  else {
    uVar1 = 0xd3c8;
  }
  return uVar1;
}


/* ---- disassembly ----
09dde4  scxt 0xfe10,#0xf2c4
09dde8  jnb 0xfd8e.0x2,0x09ddf2
09ddec  mov r4,#0xd3c8
09ddf0  jmpr cc_UC,0x09ddf6
09ddf2  LAB_09ddf2: mov r4,#0xcb34
09ddf6  LAB_09ddf6: pop 0xfe10
09ddf8  reti
*/
