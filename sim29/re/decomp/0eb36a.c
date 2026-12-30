// crk_trap60_reset @ 0eb36a  (32 bytes)

/* vec 0x60 TRAP 0x60 (bank 0xFB88): resets crank angle state pointers R8 (0x90A14 cam-only /
   0x90A18 normal) -> R0, R1 */

void crk_trap60_reset(void)

{
  ushort uVar1;
  
  uVar1 = v_cam_crk_flags;
  if ((uVar1 & 0x200) != 0) {
    uVar1 = v_crk_sync_flags;
    v_crk_sync_flags = uVar1 | 0x400;
    uVar1 = v_crk_sync_flags;
    v_crk_sync_flags = uVar1 | 0x100;
  }
  return;
}


/* ---- disassembly ----
0eb36a  scxt 0xfe10,#0xfb88
0eb36e  nop
0eb370  jnb 0xfda6.0x9,0x0eb37e
0eb374  mov r8,#0x4a14
0eb378  bset 0xfdd4.0xa
0eb37a  bset 0xfdd4.0x8
0eb37c  jmpr cc_UC,0x0eb382
0eb37e  LAB_0eb37e: mov r8,#0x4a18
0eb382  LAB_0eb382: mov r0,[r8+]
0eb384  mov r1,[r8+]
0eb386  pop 0xfe10
0eb388  reti
*/
