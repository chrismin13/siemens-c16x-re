// nvm_load_e3ce_grp @ 0dde34  (84 bytes)

/* loads from the learned-values block at ECU start (and as reset to defaults when the group bit is
   set): the learned tooth errors of the crank wheel for misfire detection (0xE3D0[4]) and how much
   learning is left (0xE3CE), +0x4B2/+0x4B4; defaults if 0xE776.9 */

void nvm_load_e3ce_grp(void)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  
  if ((v_nvm_reset_mask_a & 0x200) == 0) {
    uVar3 = 0;
    do {
      uVar2 = v_nvm_blk_base + uVar3 * 2;
      *(undefined2 *)((int3)&v_misf_wheel_corr + (uint3)(uVar3 << 1)) =
           *(undefined2 *)
            ((uint3)(uVar2 + 0x4b4) +
            (uint3)(v_nvm_blk_base_hi + ((short)uVar3 >> 0xf) * 2 + (ushort)CARRY2(uVar3,uVar3) +
                    (ushort)CARRY2(v_nvm_blk_base,uVar3 * 2) + (ushort)(0xfb4b < uVar2)) * 0x10000);
      bVar1 = (short)uVar3 < 3;
      uVar3 = uVar3 + 1;
    } while (bVar1);
    v_misf_adapt_rem = *(undefined2 *)(v_nvm_blk_base + 0x4b2);
    return;
  }
  misf_adapt_reset();
  return;
}


/* ---- disassembly ----
0dde34  mov r12,0xe776
0dde38  jb r12.0x9,0x0dde82
0dde3c  mov r12,#0x0
0dde3e  LAB_0dde3e: mov r13,r12
0dde40  mov r14,r13
0dde42  ashr r14,#0xf
0dde44  add r13,r13
0dde46  addc r14,r14
0dde48  mov r15,0xe76e
0dde4c  mov r1,0xe770
0dde50  add r15,r13
0dde52  addc r1,r14
0dde54  add r15,#0x4b4
0dde58  addc r1,#0x0
0dde5a  exts r1, #0x1
0dde5c  mov r13,[r15]
0dde5e  mov r14,r12
0dde60  shl r14,#0x1
0dde62  mov [r14+#0xe3d0],r13
0dde66  cmpi1 r12,#0x3
0dde68  jmpr cc_SLT,0x0dde3e
0dde6a  mov r12,0xe76e
0dde6e  mov r13,0xe770
0dde72  add r12,#0x4b2
0dde76  addc r13,#0x0
0dde78  exts r13, #0x1
0dde7a  mov r12,[r12]
0dde7c  mov 0xe3ce,r12
0dde80  rets
0dde82  LAB_0dde82: calls 0x0cab6c
0dde86  rets
*/
