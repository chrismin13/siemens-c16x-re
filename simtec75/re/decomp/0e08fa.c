// nvm_scan_both @ 0e08fa  (214 bytes)

/* read the ring-predecessor counters from flash 0x7800 (-> 0xF686/0xF688) and 0x7FDC (->
   0xF68A/0xF68C) (page 1, 0x0e0900/0x0e0914), then scan sector A at 0x4000 (status 0xCD06) and
   sector B at 0x6000 (status 0xCD0A) via nvm_sector_scan (0e0600); if no valid slot was found, pick
   the first slot that at least has a good CRC (bit1). Called by nvm_blk_write (0e0022) and
   nvm_blk_find (0e047e) */

void nvm_scan_both(void)

{
  ushort uVar1;
  ushort uVar2;
  
  v_nvm_prev_counter = DAT_007800;
  DAT_00f688 = DAT_007802;
  v_nvm_prev_counter_cpl = DAT_007fdc;
  DAT_00f68c = DAT_007fde;
  nvm_sector_scan(0xcd06,0x4000,0,4);
  v_nvm_flags = v_nvm_flags & 0xefff | ((v_nvm_flags & 0x800) >> 0xb) << 0xc;
  nvm_sector_scan(0xcd0a,0x6000,0,4);
  if ((v_nvm_flags & 0x100) == 0) {
    uVar2 = 0;
    do {
      if (((&v_nvm_slot_stat_a)[uVar2] & 2) != 0) {
        v_nvm_flags = v_nvm_flags | 0x100;
        uVar1 = uVar2 * 0x800 + 0x4000;
        v_nvm_slot_page = uVar1 >> 0xe;
        v_nvm_slot_ptr = uVar1 & 0x3fff;
        v_nvm_valid_counter = v_nvm_wr_counter + 1;
        DAT_00f684 = DAT_00f680 + (ushort)(0xfffe < v_nvm_wr_counter);
      }
      uVar2 = uVar2 + 1;
    } while (uVar2 < 4);
    if ((v_nvm_flags & 0x100) == 0) {
      uVar2 = 0;
      do {
        if (((&v_nvm_slot_stat_b)[uVar2] & 2) != 0) {
          v_nvm_flags = v_nvm_flags | 0x100;
          uVar1 = uVar2 * 0x800 + 0x6000;
          v_nvm_slot_page = uVar1 >> 0xe;
          v_nvm_slot_ptr = uVar1 & 0x3fff;
          v_nvm_valid_counter = v_nvm_wr_counter + 1;
          DAT_00f684 = DAT_00f680 + (ushort)(0xfffe < v_nvm_wr_counter);
        }
        uVar2 = uVar2 + 1;
      } while (uVar2 < 4);
    }
  }
  return;
}


/* ---- disassembly ----
0e08fa  mov r12,#0x3800
0e08fe  mov r13,#0x1
0e0900  extp r13, #0x2
0e0902  mov r14,[r12+]
0e0904  mov r15,[r12]
0e0906  mov 0xf686,r14
0e090a  mov 0xf688,r15
0e090e  mov r12,#0x3fdc
0e0912  mov r13,#0x1
0e0914  extp r13, #0x2
0e0916  mov r1,[r12+]
0e0918  mov r2,[r12]
0e091a  mov 0xf68a,r1
0e091e  mov 0xf68c,r2
0e0922  mov r12,#0xcd06
0e0926  mov r13,#0x4000
0e092a  mov r14,#0x0
0e092c  mov r15,#0x4
0e092e  calls 0x0e0600
0e0932  bmov 0xfd84.0xc,0xfd84.0xb
0e0936  mov r12,#0xcd0a
0e093a  mov r13,#0x6000
0e093e  mov r14,#0x0
0e0940  mov r15,#0x4
0e0942  calls 0x0e0600
0e0946  jb 0xfd84.0x8,0x0e09ce
0e094a  mov r12,#0x0
0e094c  LAB_0e094c: movb RL1,[r12+#0xcd06]
0e0950  jnb r1.0x1,0x0e0984
0e0954  bset 0xfd84.0x8
0e0956  mov r13,r12
0e0958  shl r13,#0xb
0e095a  add r13,#0x4000
0e095e  mov r14,r13
0e0960  mov r15,r14
0e0962  shr r15,#0xe
0e0964  and r14,#0x3fff
0e0968  mov 0xf68e,r14
0e096c  mov 0xf690,r15
0e0970  mov r13,0xf67e
0e0974  mov r1,0xf680
0e0978  add r13,#0x1
0e097a  addc r1,#0x0
0e097c  mov 0xf682,r13
0e0980  mov 0xf684,r1
0e0984  LAB_0e0984: add r12,#0x1
0e0986  cmp r12,#0x4
0e0988  jmpr cc_C,0x0e094c
0e098a  jb 0xfd84.0x8,0x0e09ce
0e098e  mov r12,#0x0
0e0990  LAB_0e0990: movb RL1,[r12+#0xcd0a]
0e0994  jnb r1.0x1,0x0e09c8
0e0998  bset 0xfd84.0x8
0e099a  mov r13,r12
0e099c  shl r13,#0xb
0e099e  add r13,#0x6000
0e09a2  mov r14,r13
0e09a4  mov r15,r14
0e09a6  shr r15,#0xe
0e09a8  and r14,#0x3fff
0e09ac  mov 0xf68e,r14
0e09b0  mov 0xf690,r15
0e09b4  mov r13,0xf67e
0e09b8  mov r1,0xf680
0e09bc  add r13,#0x1
0e09be  addc r1,#0x0
0e09c0  mov 0xf682,r13
0e09c4  mov 0xf684,r1
0e09c8  LAB_0e09c8: add r12,#0x1
0e09ca  cmp r12,#0x4
0e09cc  jmpr cc_C,0x0e0990
0e09ce  LAB_0e09ce: rets
*/
