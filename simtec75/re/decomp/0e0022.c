// nvm_blk_write @ 0e0022  (1116 bytes)

/* WARNING: Removing unreachable block (ram,0x0e00b0) */
/* write the adaptive block into the next 2 KB slot of the two 8 KB flash sectors 0x4000/0x6000 (4
   slots each, ring): header counter32 (+0), id[10] from R13:R12 (+4), data via nvm_store_all
   (+0x10, 0x55A bytes), CRC (+0x7E2, deliberately +2 on write error), length (+0x7DA), complemented
   counter (+0x7DC); erases the other sector when it becomes full; WDT 150 ms; R14 0x53AC selects
   key 0x96 else 0xAC */

void nvm_blk_write(ushort param_1,ushort param_2,short param_3)

{
  bool bVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  ushort unaff_r8;
  ushort unaff_r9;
  ushort local_8;
  short local_6;
  
  v_nvm_flags = v_nvm_flags & 0xf87f;
  v_nvm_wr_counter = 0;
  DAT_00f680 = 0;
  v_nvm_valid_counter = 0;
  DAT_00f684 = 0;
  v_nvm_slot_ptr = 0;
  v_nvm_slot_page = 0;
  local_6 = 0;
  v_flash_unlock_keys = 0x53;
  if (param_3 == 0x53ac) {
    DAT_00f3b7 = 0x96;
  }
  else {
    DAT_00f3b7 = 0xac;
  }
  local_8 = 0;
  do {
    (&v_nvm_blk_id_buf)[local_8] = *(undefined1 *)((uint3)param_1 + (uint3)param_2 * 0x4000);
    local_8 = local_8 + 1;
    param_1 = param_1 + 1;
  } while (local_8 < 10);
  if ((PSW & 0x800) != 0) goto LAB_0e0460;
  WDTCON = 0x9201;
  __service_watchdog();
  nvm_scan_both();
  if ((v_nvm_flags & 0x100) == 0) {
LAB_0e019a:
    sVar4 = nvm_slot_count_flag0(0xcd06,4);
    if (sVar4 == 4) {
      unaff_r8 = 0;
LAB_0e01ac:
      unaff_r9 = 1;
      uVar2 = v_nvm_flags | 0x100;
    }
    else {
LAB_0e01b0:
      v_nvm_flags = v_nvm_flags & 0xfeff;
LAB_0e01b2:
      uVar2 = v_nvm_flags | 0x200;
    }
  }
  else {
    if (0x1fff < v_nvm_slot_ptr) {
      sVar4 = nvm_slot_first_flag0(0xcd0a,4);
      if (sVar4 == 4) {
        local_6 = *(short *)((uint3)(v_nvm_slot_ptr + 0x7d6) + (uint3)v_nvm_slot_page * 0x4000);
        unaff_r8 = v_nvm_slot_ptr;
        unaff_r9 = v_nvm_slot_page;
        if ((local_6 != 0x3c) && ((v_nvm_flags & 0x800) == 0)) goto LAB_0e019a;
        goto LAB_0e01b0;
      }
      uVar2 = sVar4 * 0x800 + 0x6000;
      unaff_r9 = uVar2 >> 0xe;
      unaff_r8 = uVar2 & 0x3fff;
      uVar2 = v_nvm_flags | 0x100;
      if ((sVar4 == 0) ||
         ((uVar3 = v_nvm_flags & 0x800, v_nvm_flags = uVar2, uVar3 == 0 &&
          (sVar4 = nvm_slot_count_flag0(0xcd06,4), uVar2 = v_nvm_flags, sVar4 == 4))))
      goto LAB_0e01b4;
      goto LAB_0e01b2;
    }
    sVar4 = nvm_slot_first_flag0(0xcd06,4);
    unaff_r9 = v_nvm_slot_page;
    unaff_r8 = v_nvm_slot_ptr;
    if (sVar4 == 4) {
      local_6 = *(short *)((uint3)(v_nvm_slot_ptr + 0x7d6) + (uint3)v_nvm_slot_page * 0x4000);
      if (((local_6 != 0x3c) && ((v_nvm_flags & 0x1000) == 0)) &&
         (sVar4 = nvm_slot_count_flag0(0xcd0a,4), sVar4 == 4)) {
        unaff_r8 = 0x2000;
        goto LAB_0e01ac;
      }
      v_nvm_flags = v_nvm_flags & 0xfeff;
    }
    else {
      uVar2 = sVar4 * 0x800 + 0x4000;
      unaff_r9 = uVar2 >> 0xe;
      unaff_r8 = uVar2 & 0x3fff;
      uVar2 = v_nvm_flags | 0x100;
      if ((sVar4 == 0) ||
         ((uVar3 = v_nvm_flags & 0x1000, v_nvm_flags = uVar2, uVar3 == 0 &&
          (sVar4 = nvm_slot_count_flag0(0xcd0a,4), uVar2 = v_nvm_flags, sVar4 == 4))))
      goto LAB_0e01b4;
    }
    uVar2 = v_nvm_flags | 0x400;
  }
LAB_0e01b4:
  v_nvm_flags = uVar2;
  uVar2 = v_nvm_wr_counter - v_nvm_valid_counter;
  if (((DAT_00f680 - DAT_00f684) - (ushort)(v_nvm_wr_counter < v_nvm_valid_counter) !=
       (ushort)(uVar2 < 0x80) || uVar2 != 0x80) &&
      (DAT_00f680 - DAT_00f684 != (ushort)(v_nvm_wr_counter < v_nvm_valid_counter) || uVar2 >= 0x80)
     ) {
    v_nvm_wr_counter = v_nvm_valid_counter;
    DAT_00f680 = DAT_00f684;
  }
  bVar1 = v_nvm_wr_counter != 0xffff;
  v_nvm_wr_counter = v_nvm_wr_counter + 1;
  DAT_00f680 = (DAT_00f680 + 1) - (ushort)bVar1;
  if (DAT_00f680 + 1 == (ushort)(v_nvm_wr_counter != 0xffff) && v_nvm_wr_counter == 0xffff) {
    v_nvm_wr_counter = 0xfffe;
    DAT_00f680 = 0xffff;
  }
  DAT_00f3b8 = 0xca;
  DAT_00f3b9 = 0x35;
  if ((v_nvm_flags & 0x100) == 0) {
    if (local_6 != 0) {
      v_flash_unlock_keys = 0x65;
      nvm_flash_write(unaff_r8 + 0x7d6 | unaff_r9 << 0xe,unaff_r9 >> 2,&local_8,2);
      v_flash_unlock_keys = 0x53;
    }
    if ((v_nvm_flags & 0x200) == 0) {
      if ((v_nvm_flags & 0x400) != 0) {
        nvm_flash_erase(0x6000,0);
        nvm_sector_mark_erased(0xcd0a,0x6000,0,4);
        local_8 = nvm_slot_first_flag0(0xcd0a,4);
        if (local_8 == 4) {
          local_8 = 0;
        }
        uVar2 = local_8 * 0x800 + 0x6000;
        unaff_r9 = uVar2 >> 0xe;
        unaff_r8 = uVar2 & 0x3fff;
      }
    }
    else {
      nvm_flash_erase(0x4000,0);
      nvm_sector_mark_erased(0xcd06,0x4000,0,4);
      local_8 = nvm_slot_first_flag0(0xcd06,4);
      if (local_8 == 4) {
        local_8 = 0;
      }
      uVar2 = local_8 * 0x800 + 0x4000;
      unaff_r9 = uVar2 >> 0xe;
      unaff_r8 = uVar2 & 0x3fff;
    }
    v_nvm_flags = v_nvm_flags & 63999;
  }
  v_nvm_flags = v_nvm_flags & 0xff7f;
  nvm_flash_write(unaff_r8 | unaff_r9 << 0xe,unaff_r9 >> 2,0xf67e,4);
  v_nvm_wr_counter = ~v_nvm_wr_counter;
  DAT_00f680 = ~DAT_00f680;
  nvm_flash_write(unaff_r8 + 0x7dc | unaff_r9 << 0xe,unaff_r9 >> 2,0xf67e,4);
  nvm_flash_write(unaff_r8 + 4 | unaff_r9 << 0xe,unaff_r9 >> 2,0xcd0e,10);
  v_nvm_slot_ptr = unaff_r8 + 0x10;
  v_nvm_slot_page = unaff_r9;
  nvm_store_all();
  sVar4 = prog_adapt_block_len + 0x10;
  if ((v_nvm_flags & 0x80) == 0) {
    v_nvm_prev_counter = 0;
    DAT_00f688 = 0;
    nvm_flash_write(unaff_r8 + 0xe | unaff_r9 << 0xe,unaff_r9 >> 2,0xf686,2);
    nvm_crc16_far(unaff_r8,unaff_r9,sVar4);
  }
  else {
    nvm_crc16_far(unaff_r8,unaff_r9,sVar4);
  }
  nvm_flash_write(unaff_r8 + 0x7e2 | unaff_r9 << 0xe,unaff_r9 >> 2,&local_6,2);
  nvm_flash_write(unaff_r8 + 0x7da | unaff_r9 << 0xe,unaff_r9 >> 2,&local_8,2);
  if ((v_nvm_flags & 0x400) == 0) {
    if ((v_nvm_flags & 0x200) != 0) {
      nvm_flash_write(unaff_r8 + 0x7d6 | unaff_r9 << 0xe,unaff_r9 >> 2,&local_8,2);
      nvm_flash_erase(0x4000,0);
      goto LAB_0e0432;
    }
  }
  else {
    nvm_flash_write(unaff_r8 + 0x7d6 | unaff_r9 << 0xe,unaff_r9 >> 2,&local_8,2);
    nvm_flash_erase(0x6000,0);
LAB_0e0432:
    v_flash_unlock_keys = 0x65;
    nvm_flash_write(unaff_r8 + 0x7d6 | unaff_r9 << 0xe,unaff_r9 >> 2,&local_8,2);
  }
  WDTCON = 0x9201;
  __service_watchdog();
LAB_0e0460:
  v_flash_unlock_keys = 0;
  DAT_00f3b7 = 0;
  DAT_00f3b8 = 0;
  DAT_00f3b9 = 0;
  v_nvm_flags = v_nvm_flags & 0xf8ff;
  return;
}


/* ---- disassembly ----
0e0022  mov [-r0],r9
0e0024  mov [-r0],r8
0e0026  sub r0,#0x4
0e0028  bclr 0xfd84.0x7
0e002a  bclr 0xfd84.0x8
0e002c  bclr 0xfd84.0xa
0e002e  bclr 0xfd84.0x9
0e0030  mov 0xf67e,0xff1c
0e0034  mov 0xf680,0xff1c
0e0038  mov 0xf682,0xff1c
0e003c  mov 0xf684,0xff1c
0e0040  mov r15,#0x0
0e0042  mov r1,#0x0
0e0044  mov 0xf68e,r15
0e0048  mov 0xf690,r1
0e004c  mov r2,#0x0
0e004e  mov [r0+#0x2],r2
0e0052  movb RL3,#0x53
0e0056  movb 0xf3b6,RL3
0e005a  cmp r14,#0x53ac
0e005e  jmpr cc_NE,0x0e006a
0e0060  movb RL4,#0x96
0e0064  movb 0xf3b7,RL4
0e0068  jmpr cc_UC,0x0e0072
0e006a  LAB_0e006a: movb RL1,#0xac
0e006e  movb 0xf3b7,RL1
0e0072  LAB_0e0072: mov r14,#0x0
0e0074  mov [r0],r14
0e0076  LAB_0e0076: extp r13, #0x1
0e0078  movb RL1,[r12]
0e007a  mov r14,[r0]
0e007c  movb [r14+#0xcd0e],RL1
0e0080  mov r14,[r0]
0e0082  add r14,#0x1
0e0084  mov [r0],r14
0e0086  add r12,#0x1
0e0088  cmp r14,#0xa
0e008c  jmpr cc_C,0x0e0076
0e008e  jnb 0xff10.0xb,0x0e0096
0e0092  jmpa cc_UC,0x0e0460
0e0096  LAB_0e0096: mov 0xffae,#0x9201
0e009a  srvwdt
0e009e  calls 0x0e08fa
0e00a2  jb 0xfd84.0x8,0x0e00aa
0e00a6  jmpa cc_UC,0x0e019a
0e00aa  LAB_0e00aa: mov r8,0xf68e
0e00ae  cmp r8,#0x0
0e00b0  jmpa cc_C,0x0e013e
0e00b4  mov r9,0xf68e
0e00b8  cmp r9,#0x2000
0e00bc  jmpa cc_NC,0x0e013e
0e00c0  mov r12,#0xcd06
0e00c4  mov r13,#0x4
0e00c6  calls 0x0e059c
0e00ca  mov [r0],r4
0e00cc  cmp r4,#0x4
0e00ce  jmpr cc_NE,0x0e0108
0e00d0  mov r8,0xf68e
0e00d4  mov r9,0xf690
0e00d8  extp r9, #0x1
0e00da  mov r12,[r8+#0x7d6]
0e00de  mov [r0+#0x2],r12
0e00e2  cmp r12,#0x3c
0e00e6  jmpr cc_EQ,0x0e0104
0e00e8  jb 0xfd84.0xc,0x0e0104
0e00ec  mov r12,#0xcd0a
0e00f0  mov r13,#0x4
0e00f2  calls 0x0e05e0
0e00f6  cmp r4,#0x4
0e00f8  jmpr cc_NE,0x0e0104
0e00fa  mov r8,#0x2000
0e00fe  mov r9,#0x1
0e0100  jmpa cc_UC,0x0e01ac
0e0104  LAB_0e0104: bclr 0xfd84.0x8
0e0106  jmpr cc_UC,0x0e0138
0e0108  LAB_0e0108: mov r12,[r0]
0e010a  shl r12,#0xb
0e010c  add r12,#0x4000
0e0110  mov r8,r12
0e0112  mov r9,r8
0e0114  shr r9,#0xe
0e0116  and r8,#0x3fff
0e011a  bset 0xfd84.0x8
0e011c  mov r12,[r0]
0e011e  cmp r12,#0x1
0e0120  jmpa cc_C,0x0e01b4
0e0124  jb 0xfd84.0xc,0x0e0138
0e0128  mov r12,#0xcd0a
0e012c  mov r13,#0x4
0e012e  calls 0x0e05e0
0e0132  cmp r4,#0x4
0e0134  jmpa cc_EQ,0x0e01b4
0e0138  LAB_0e0138: bset 0xfd84.0xa
0e013a  jmpa cc_UC,0x0e01b4
0e013e  LAB_0e013e: mov r12,#0xcd0a
0e0142  mov r13,#0x4
0e0144  calls 0x0e059c
0e0148  mov [r0],r4
0e014a  cmp r4,#0x4
0e014c  jmpr cc_NE,0x0e016c
0e014e  mov r8,0xf68e
0e0152  mov r9,0xf690
0e0156  extp r9, #0x1
0e0158  mov r12,[r8+#0x7d6]
0e015c  mov [r0+#0x2],r12
0e0160  cmp r12,#0x3c
0e0164  jmpr cc_EQ,0x0e01b0
0e0166  jnb 0xfd84.0xb,0x0e019a
0e016a  jmpr cc_UC,0x0e01b0
0e016c  LAB_0e016c: mov r12,[r0]
0e016e  shl r12,#0xb
0e0170  add r12,#0x6000
0e0174  mov r8,r12
0e0176  mov r9,r8
0e0178  shr r9,#0xe
0e017a  and r8,#0x3fff
0e017e  bset 0xfd84.0x8
0e0180  mov r12,[r0]
0e0182  cmp r12,#0x1
0e0184  jmpr cc_C,0x0e01b4
0e0186  jb 0xfd84.0xb,0x0e01b2
0e018a  mov r12,#0xcd06
0e018e  mov r13,#0x4
0e0190  calls 0x0e05e0
0e0194  cmp r4,#0x4
0e0196  jmpr cc_EQ,0x0e01b4
0e0198  jmpr cc_UC,0x0e01b2
0e019a  LAB_0e019a: mov r12,#0xcd06
0e019e  mov r13,#0x4
0e01a0  calls 0x0e05e0
0e01a4  cmp r4,#0x4
0e01a6  jmpr cc_NE,0x0e01b0
0e01a8  mov r8,#0x0
0e01aa  mov r9,#0x1
0e01ac  LAB_0e01ac: bset 0xfd84.0x8
0e01ae  jmpr cc_UC,0x0e01b4
0e01b0  LAB_0e01b0: bclr 0xfd84.0x8
0e01b2  LAB_0e01b2: bset 0xfd84.0x9
0e01b4  LAB_0e01b4: mov r12,0xf67e
0e01b8  mov r13,0xf680
0e01bc  sub r12,0xf682
0e01c0  subc r13,0xf684
0e01c4  sub r12,#0x80
0e01c8  subc r13,#0x0
0e01ca  jmpr cc_ULE,0x0e01dc
0e01cc  mov r12,0xf682
0e01d0  mov r13,0xf684
0e01d4  mov 0xf67e,r12
0e01d8  mov 0xf680,r13
0e01dc  LAB_0e01dc: sub 0xf67e,0xff1e
0e01e0  subc 0xf680,0xff1e
0e01e4  mov r12,0xf67e
0e01e8  mov r13,0xf680
0e01ec  sub r12,#0xffff
0e01f0  subc r13,#0xffff
0e01f4  jmpr cc_NE,0x0e0202
0e01f6  mov r12,#0xfffe
0e01fa  mov 0xf67e,r12
0e01fe  mov 0xf680,0xff1e
0e0202  LAB_0e0202: movb RL1,#0xca
0e0206  movb 0xf3b8,RL1
0e020a  movb RL2,#0x35
0e020e  movb 0xf3b9,RL2
0e0212  jb 0xfd84.0x8,0x0e02d8
0e0216  mov r12,[r0+#0x2]
0e021a  jmpr cc_EQ,0x0e024a
0e021c  movb RL3,#0x65
0e0220  movb 0xf3b6,RL3
0e0224  mov r13,#0x3c
0e0228  mov [r0],r13
0e022a  mov r12,r8
0e022c  mov r13,r9
0e022e  add r12,#0x7d6
0e0232  mov r14,r13
0e0234  shl r14,#0xe
0e0236  or r12,r14
0e0238  shr r13,#0x2
0e023a  mov r14,r0
0e023c  mov r15,#0x2
0e023e  calls 0x0dfa30
0e0242  movb RL1,#0x53
0e0246  movb 0xf3b6,RL1
0e024a  LAB_0e024a: jnb 0xfd84.0x9,0x0e0290
0e024e  mov r12,#0x4000
0e0252  mov r13,#0x0
0e0254  calls 0x0dfa60
0e0258  mov r12,#0xcd06
0e025c  mov r13,#0x4000
0e0260  mov r14,#0x0
0e0262  mov r15,#0x4
0e0264  calls 0x0e09d0
0e0268  mov r12,#0xcd06
0e026c  mov r13,#0x4
0e026e  calls 0x0e059c
0e0272  mov [r0],r4
0e0274  cmp r4,#0x4
0e0276  jmpr cc_NE,0x0e027c
0e0278  mov r8,#0x0
0e027a  mov [r0],r8
0e027c  LAB_0e027c: mov r12,[r0]
0e027e  shl r12,#0xb
0e0280  add r12,#0x4000
0e0284  mov r8,r12
0e0286  mov r9,r8
0e0288  shr r9,#0xe
0e028a  and r8,#0x3fff
0e028e  jmpr cc_UC,0x0e02d4
0e0290  LAB_0e0290: jnb 0xfd84.0xa,0x0e02d4
0e0294  mov r12,#0x6000
0e0298  mov r13,#0x0
0e029a  calls 0x0dfa60
0e029e  mov r12,#0xcd0a
0e02a2  mov r13,#0x6000
0e02a6  mov r14,#0x0
0e02a8  mov r15,#0x4
0e02aa  calls 0x0e09d0
0e02ae  mov r12,#0xcd0a
0e02b2  mov r13,#0x4
0e02b4  calls 0x0e059c
0e02b8  mov [r0],r4
0e02ba  cmp r4,#0x4
0e02bc  jmpr cc_NE,0x0e02c2
0e02be  mov r8,#0x0
0e02c0  mov [r0],r8
0e02c2  LAB_0e02c2: mov r12,[r0]
0e02c4  shl r12,#0xb
0e02c6  add r12,#0x6000
0e02ca  mov r8,r12
0e02cc  mov r9,r8
0e02ce  shr r9,#0xe
0e02d0  and r8,#0x3fff
0e02d4  LAB_0e02d4: bclr 0xfd84.0xa
0e02d6  bclr 0xfd84.0x9
0e02d8  LAB_0e02d8: bclr 0xfd84.0x7
0e02da  mov r12,r8
0e02dc  mov r13,r9
0e02de  mov r14,r13
0e02e0  shl r14,#0xe
0e02e2  or r12,r14
0e02e4  shr r13,#0x2
0e02e6  mov r14,#0xf67e
0e02ea  mov r15,#0x4
0e02ec  calls 0x0dfa30
0e02f0  mov r12,0xf67e
0e02f4  mov r13,0xf680
0e02f8  cpl r12
0e02fa  cpl r13
0e02fc  mov 0xf67e,r12
0e0300  mov 0xf680,r13
0e0304  mov r12,r8
0e0306  mov r13,r9
0e0308  add r12,#0x7dc
0e030c  mov r14,r13
0e030e  shl r14,#0xe
0e0310  or r12,r14
0e0312  shr r13,#0x2
0e0314  mov r14,#0xf67e
0e0318  mov r15,#0x4
0e031a  calls 0x0dfa30
0e031e  mov r12,r8
0e0320  mov r13,r9
0e0322  add r12,#0x4
0e0324  mov r14,r13
0e0326  shl r14,#0xe
0e0328  or r12,r14
0e032a  shr r13,#0x2
0e032c  mov r14,#0xcd0e
0e0330  mov r15,#0xa
0e0332  calls 0x0dfa30
0e0336  mov r12,r8
0e0338  mov r13,r9
0e033a  add r12,#0x10
0e033e  mov 0xf68e,r12
0e0342  mov 0xf690,r13
0e0346  calls 0x0df7d4
0e034a  mov [r0],0xadcc
0e034e  mov r12,[r0]
0e0350  add r12,#0x10
0e0354  mov [r0],r12
0e0356  jnb 0xfd84.0x7,0x0e0370
0e035a  mov r12,r8
0e035c  mov r13,r9
0e035e  mov r14,[r0]
0e0360  calls 0x0e0000
0e0364  mov [r0+#0x2],r4
0e0368  add r4,#0x2
0e036a  mov [r0+#0x2],r4
0e036e  jmpr cc_UC,0x0e03a6
0e0370  LAB_0e0370: mov r12,0xff1c
0e0374  mov r13,#0x0
0e0376  mov 0xf686,r12
0e037a  mov 0xf688,r13
0e037e  mov r12,r8
0e0380  mov r13,r9
0e0382  add r12,#0xe
0e0386  mov r14,r13
0e0388  shl r14,#0xe
0e038a  or r12,r14
0e038c  shr r13,#0x2
0e038e  mov r14,#0xf686
0e0392  mov r15,#0x2
0e0394  calls 0x0dfa30
0e0398  mov r12,r8
0e039a  mov r13,r9
0e039c  mov r14,[r0]
0e039e  calls 0x0e0000
0e03a2  mov [r0+#0x2],r4
0e03a6  LAB_0e03a6: mov r12,r8
0e03a8  mov r13,r9
0e03aa  add r12,#0x7e2
0e03ae  mov r14,r13
0e03b0  shl r14,#0xe
0e03b2  or r12,r14
0e03b4  shr r13,#0x2
0e03b6  mov r14,#0x2
0e03b8  add r14,r0
0e03ba  mov r15,#0x2
0e03bc  calls 0x0dfa30
0e03c0  mov r12,r8
0e03c2  mov r13,r9
0e03c4  add r12,#0x7da
0e03c8  mov r14,r13
0e03ca  shl r14,#0xe
0e03cc  or r12,r14
0e03ce  shr r13,#0x2
0e03d0  mov r14,r0
0e03d2  mov r15,#0x2
0e03d4  calls 0x0dfa30
0e03d8  jnb 0xfd84.0xa,0x0e0406
0e03dc  mov r12,#0x7c3e
0e03e0  mov [r0],r12
0e03e2  mov r12,r8
0e03e4  mov r13,r9
0e03e6  add r12,#0x7d6
0e03ea  mov r14,r13
0e03ec  shl r14,#0xe
0e03ee  or r12,r14
0e03f0  shr r13,#0x2
0e03f2  mov r14,r0
0e03f4  mov r15,#0x2
0e03f6  calls 0x0dfa30
0e03fa  mov r12,#0x6000
0e03fe  mov r13,#0x0
0e0400  calls 0x0dfa60
0e0404  jmpr cc_UC,0x0e0432
0e0406  LAB_0e0406: jnb 0xfd84.0x9,0x0e0458
0e040a  mov r12,#0x7c3e
0e040e  mov [r0],r12
0e0410  mov r12,r8
0e0412  mov r13,r9
0e0414  add r12,#0x7d6
0e0418  mov r14,r13
0e041a  shl r14,#0xe
0e041c  or r12,r14
0e041e  shr r13,#0x2
0e0420  mov r14,r0
0e0422  mov r15,#0x2
0e0424  calls 0x0dfa30
0e0428  mov r12,#0x4000
0e042c  mov r13,#0x0
0e042e  calls 0x0dfa60
0e0432  LAB_0e0432: movb RL1,#0x65
0e0436  movb 0xf3b6,RL1
0e043a  mov r12,#0x383c
0e043e  mov [r0],r12
0e0440  mov r12,r8
0e0442  mov r13,r9
0e0444  add r12,#0x7d6
0e0448  mov r8,r13
0e044a  shl r8,#0xe
0e044c  or r12,r8
0e044e  shr r13,#0x2
0e0450  mov r14,r0
0e0452  mov r15,#0x2
0e0454  calls 0x0dfa30
0e0458  LAB_0e0458: mov 0xffae,#0x9201
0e045c  srvwdt
0e0460  LAB_0e0460: movb 0xf3b6,0xff1c
0e0464  movb 0xf3b7,0xff1c
0e0468  movb 0xf3b8,0xff1c
0e046c  movb 0xf3b9,0xff1c
0e0470  bclr 0xfd84.0x8
0e0472  bclr 0xfd84.0x9
0e0474  bclr 0xfd84.0xa
0e0476  add r0,#0x4
0e0478  mov r8,[r0+]
0e047a  mov r9,[r0+]
0e047c  rets
*/
