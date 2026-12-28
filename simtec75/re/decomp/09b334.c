// nvm_calram_writeback @ 09b334  (210 bytes)

/* power-down: compares cal IDs 0x70010/20/30 (12 bytes each, masked) with prog 0x90068/74/80;
   erases/writes overlay RAM via boot service 0x208 when 0xFD84.1/.2 */

void nvm_calram_writeback(void)

{
  short sVar1;
  ushort uVar2;
  ushort uVar3;
  
  if (((v_nvm_flags & 1) == 0) && ((DAT_00f3a0 & 0x1000) == 0)) {
    if ((v_nvm_flags & 2) != 0) {
      uVar3 = 0xfc00;
      uVar2 = 0;
      do {
        sVar1 = (short)uVar3 >> 0xf;
        uVar3 = uVar3 << 1 | -sVar1;
        if ((-sVar1 != 0) &&
           (((*(char *)((uint3)(uVar2 + 0x10 & 0x3fff) + 0x70000) !=
              *(char *)((uint3)uVar2 + 0x90068) ||
             (*(char *)((uint3)(uVar2 + 0x20 & 0x3fff) + 0x70000) !=
              *(char *)((uint3)uVar2 + 0x90074))) ||
            (*(char *)((uint3)(uVar2 + 0x30 & 0x3fff) + 0x70000) !=
             *(char *)((uint3)uVar2 + 0x90080))))) {
          v_nvm_flags = v_nvm_flags & 0xfffd;
          break;
        }
        uVar2 = uVar2 + 1;
      } while (uVar2 < 0xc);
    }
    if (((v_nvm_flags & 2) != 0) || ((v_nvm_flags & 4) != 0)) {
      if (((v_nvm_flags & 4) == 0) || ((v_nvm_flags & 2) != 0)) {
        if ((v_nvm_flags & 2) != 0) {
          PSW = PSW & 0xffbf | ((v_nvm_flags & 4) >> 2) << 6;
        }
      }
      else {
        nvm_calram_copy();
        v_nvm_flags = v_nvm_flags | 2;
      }
      v_flash_unlock_keys = 0x65;
      DAT_00f3b7 = 0xac;
      DAT_00f3b8 = 0xca;
      DAT_00f3b9 = 0x35;
      ADDRSEL2 = 0x402;
      v_flash_svc_key = 0x20;
      v_flash_svc_args = 0;
      DAT_00f3a4 = 7;
      sys_call_far_r4r5();
      if ((DAT_00fd14 & 0x2000) != 0) {
        if ((v_nvm_flags & 2) != 0) {
          nvm_calram_flash_a();
          v_nvm_flags = v_nvm_flags & 0xfffd;
        }
        if ((v_nvm_flags & 4) != 0) {
          nvm_calram_flash_b();
          v_nvm_flags = v_nvm_flags & 0xfffb;
        }
      }
    }
  }
  return;
}


/* ---- disassembly ----
09b334  jnb 0xfd84.0x0,0x09b33c
09b338  jmpa cc_UC,0x09b404
09b33c  LAB_09b33c: mov r12,0xf3a0
09b340  jb r12.0xc,0x09b404
09b344  jnb 0xfd84.0x1,0x09b384
09b348  mov r13,#0xfc00
09b34c  mov r12,#0x0
09b34e  LAB_09b34e: rol r13,#0x1
09b350  jnb r13.0x0,0x09b37c
09b354  movb RL1,[r12+#0x10]
09b358  movb RL2,[r12+#0x8068]
09b35c  cmpb RL1,RL2
09b35e  jmpr cc_NE,0x09b378
09b360  movb RL1,[r12+#0x20]
09b364  movb RL2,[r12+#0x8074]
09b368  cmpb RL1,RL2
09b36a  jmpr cc_NE,0x09b378
09b36c  movb RL1,[r12+#0x30]
09b370  movb RL2,[r12+#0x8080]
09b374  cmpb RL1,RL2
09b376  jmpr cc_EQ,0x09b37c
09b378  LAB_09b378: bclr 0xfd84.0x1
09b37a  jmpr cc_UC,0x09b384
09b37c  LAB_09b37c: add r12,#0x1
09b37e  cmp r12,#0xc
09b382  jmpr cc_C,0x09b34e
09b384  LAB_09b384: jb 0xfd84.0x1,0x09b38c
09b388  jnb 0xfd84.0x2,0x09b404
09b38c  LAB_09b38c: jnb 0xfd84.0x2,0x09b39c
09b390  jb 0xfd84.0x1,0x09b39c
09b394  calls 0x09b406
09b398  bset 0xfd84.0x1
09b39a  jmpr cc_UC,0x09b3a4
09b39c  LAB_09b39c: jnb 0xfd84.0x1,0x09b3a4
09b3a0  bmov 0xff10.0x6,0xfd84.0x2
09b3a4  LAB_09b3a4: movb RL1,#0x65
09b3a8  movb 0xf3b6,RL1
09b3ac  movb RL2,#0xac
09b3b0  movb 0xf3b7,RL2
09b3b4  movb RL3,#0xca
09b3b8  movb 0xf3b8,RL3
09b3bc  movb RL4,#0x35
09b3c0  movb 0xf3b9,RL4
09b3c4  mov 0xfe1a,#0x402
09b3c8  movb RL5,#0x20
09b3cc  movb 0xc199,RL5
09b3d0  mov r12,#0x0
09b3d2  mov r13,#0x7
09b3d4  mov 0xf3a2,r12
09b3d8  mov 0xf3a4,r13
09b3dc  extp 0x0, #0x2
09b3e0  mov r4,0x208
09b3e4  mov r5,0x20a
09b3e8  calls 0x0bfff8
09b3ec  jnb 0xfd14.0xd,0x09b404
09b3f0  jnb 0xfd84.0x1,0x09b3fa
09b3f4  calls 0x09b4f6
09b3f8  bclr 0xfd84.0x1
09b3fa  LAB_09b3fa: jnb 0xfd84.0x2,0x09b404
09b3fe  calls 0x09b624
09b402  caseD_1b: bclr 0xfd84.0x2
09b404  LAB_09b404: rets
*/
