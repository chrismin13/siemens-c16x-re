// knk_noise_range_check @ 0bfe4a  (32 bytes)

/* clear P0325 sensor-stuck flag FDAE.4 when knock noise floor high byte is within [5, 240] */

void knk_noise_range_check(void)

{
  ushort uVar1;
  
  uVar1 = (ushort)v_knk_cyl_slot * 2 + 0xd687;
  if ((*(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000) <= c_knk_noise_max) &&
     (c_knk_noise_min < *(byte *)((uint3)(uVar1 & 0x3fff) + 0x70000))) {
    v_knk_flags = v_knk_flags & 0xffef;
  }
  return;
}


/* ---- disassembly ----
0bfe4a  mov r12,#0xd687
0bfe4e  movbz r13,0xca5e
0bfe52  shl r13,#0x1
0bfe54  add r12,r13
0bfe56  movb RL1,[r12]
0bfe58  cmpb RL1,0x2a3
0bfe5c  jmpr cc_UGT,0x0bfe68
0bfe5e  movb RL1,[r12]
0bfe60  cmpb RL1,0x2a5
0bfe64  jmpr cc_ULE,0x0bfe68
0bfe66  bclr 0xfdae.0x4
0bfe68  LAB_0bfe68: rets
*/
