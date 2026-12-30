// diag_hist_lid_read @ 09fc80  (428 bytes)

/* KWP $21 LID 0x90..0x99 & 0x9D reader: returns 29-byte NVM slots 0xC207/24/41/5E (LIDs 0x90..0x93)
   or gathers live diagnostic blocks via pointer tables 0x910FC..0x9123E (LIDs 0x94..0x99) */

undefined1 diag_hist_lid_read(undefined2 param_1,byte param_2,ushort param_3,undefined2 param_4)

{
  undefined1 uVar1;
  
  uVar1 = 2;
  switch((char)param_1 + 'p') {
  case '\0':
    if (0x1c < param_2) {
      diag_hist_memcpy_u8(0xc207,0x1d,param_4);
      *(undefined1 *)((uint3)(param_3 & 0x3fff) + 0xf0000) = 0x1d;
      uVar1 = 1;
    }
    break;
  case '\x01':
    if (0x1c < param_2) {
      diag_hist_memcpy_u8(0xc224,0x1d,param_4);
      *(undefined1 *)((uint3)(param_3 & 0x3fff) + 0xf0000) = 0x1d;
      uVar1 = 1;
    }
    break;
  case '\x02':
    if (0x1c < param_2) {
      diag_hist_memcpy_u8(0xc241,0x1d,param_4);
      *(undefined1 *)((uint3)(param_3 & 0x3fff) + 0xf0000) = 0x1d;
      uVar1 = 1;
    }
    break;
  case '\x03':
    if (0x1c < param_2) {
      diag_hist_memcpy_u8(0xc25e,0x1d,param_4);
      *(undefined1 *)((uint3)(param_3 & 0x3fff) + 0xf0000) = 0x1d;
      uVar1 = 1;
    }
    break;
  case '\x04':
    if (DAT_09113c <= param_2) {
      diag_hist_live_pack(param_1);
      diag_hist_gather_ptrs(param_4,0x50fc,DAT_09113c);
      *(byte *)((uint3)(param_3 & 0x3fff) + 0xf0000) = DAT_09113c;
      uVar1 = 1;
    }
    break;
  case '\x05':
    if (DAT_091170 <= param_2) {
      diag_hist_live_pack(param_1);
      diag_hist_gather_ptrs(param_4,0x513e,DAT_091170);
      *(byte *)((uint3)(param_3 & 0x3fff) + 0xf0000) = DAT_091170;
      uVar1 = 1;
    }
    break;
  case '\x06':
    if (DAT_09119e <= param_2) {
      diag_hist_live_pack(param_1);
      diag_hist_gather_ptrs(param_4,0x5172,DAT_09119e);
      *(byte *)((uint3)(param_3 & 0x3fff) + 0xf0000) = DAT_09119e;
      uVar1 = 1;
    }
    break;
  case '\a':
    if (DAT_0911b4 <= param_2) {
      diag_hist_live_pack(param_1);
      diag_hist_gather_ptrs(param_4,0x51a0,DAT_0911b4);
      *(byte *)((uint3)(param_3 & 0x3fff) + 0xf0000) = DAT_0911b4;
      uVar1 = 1;
    }
    break;
  case '\b':
    if (DAT_0911e0 <= param_2) {
      diag_hist_live_pack(param_1);
      diag_hist_gather_ptrs(param_4,0x51b6,DAT_0911e0);
      *(byte *)((uint3)(param_3 & 0x3fff) + 0xf0000) = DAT_0911e0;
      uVar1 = 1;
    }
    break;
  case '\t':
    if (DAT_09123e <= param_2) {
      diag_hist_live_pack(param_1);
      diag_hist_gather_ptrs(param_4,0x51e2,DAT_09123e);
      *(byte *)((uint3)(param_3 & 0x3fff) + 0xf0000) = DAT_09123e;
      uVar1 = 1;
    }
    break;
  case '\r':
    if (DAT_091262 <= param_2) {
      diag_hist_live_pack(param_1);
      diag_hist_gather_ptrs(param_4,0x5240,DAT_091262);
      *(byte *)((uint3)(param_3 & 0x3fff) + 0xf0000) = DAT_091262;
      uVar1 = 1;
    }
  }
  return uVar1;
}


/* ---- disassembly ----
09fc80  mov [-r0],r12
09fc82  mov [-r0],r9
09fc84  mov [-r0],r8
09fc86  mov [-r0],r7
09fc88  mov [-r0],r6
09fc8a  mov r7,r13
09fc8c  mov r8,r15
09fc8e  mov r9,r14
09fc90  movb RL6,#0x2
09fc92  mov r4,r12
09fc94  subb RL4,#0x90
09fc98  cmpb RL4,#0xd
09fc9c  jmpa cc_UGT,0x09fe1e
09fca0  movbz r4,RL4
09fca2  shl r4,#0x1
09fca4  add r4,#0x52a8
09fca8  mov r4,[r4]
09fcaa  switchD: jmpi cc_UC,[r4]
09fcac  caseD_0: movbz r4,RL7
09fcae  cmp r4,#0x1d
09fcb2  jmpa cc_SLT,0x09fe1e
09fcb6  jmpa cc_UC,0x09fe08
09fcba  caseD_1: movbz r4,RL7
09fcbc  cmp r4,#0x1d
09fcc0  jmpa cc_SLT,0x09fe1e
09fcc4  mov r12,#0xc224
09fcc8  mov r13,#0x1d
09fccc  mov r14,r8
09fcce  calla cc_UC,0x09fe2c
09fcd2  movb RL4,#0x1d
09fcd6  movb [r9],RL4
09fcd8  movb RL6,#0x1
09fcda  jmpa cc_UC,0x09fe1e
09fcde  caseD_2: movbz r4,RL7
09fce0  cmp r4,#0x1d
09fce4  jmpa cc_SLT,0x09fe1e
09fce8  mov r12,#0xc241
09fcec  mov r13,#0x1d
09fcf0  mov r14,r8
09fcf2  calla cc_UC,0x09fe2c
09fcf6  movb RL4,#0x1d
09fcfa  movb [r9],RL4
09fcfc  movb RL6,#0x1
09fcfe  jmpa cc_UC,0x09fe1e
09fd02  caseD_3: movbz r4,RL7
09fd04  cmp r4,#0x1d
09fd08  jmpa cc_SLT,0x09fe1e
09fd0c  mov r12,#0xc25e
09fd10  mov r13,#0x1d
09fd14  mov r14,r8
09fd16  calla cc_UC,0x09fe2c
09fd1a  movb RL4,#0x1d
09fd1e  movb [r9],RL4
09fd20  movb RL6,#0x1
09fd22  jmpa cc_UC,0x09fe1e
09fd26  caseD_4: cmpb RL7,0x513c
09fd2a  jmpa cc_C,0x09fe1e
09fd2e  calls 0x09f7c8
09fd32  mov r12,r8
09fd34  mov r13,#0x50fc
09fd38  movbz r14,0x513c
09fd3c  calla cc_UC,0x09fe48
09fd40  movb [r9],0x513c
09fd44  movb RL6,#0x1
09fd46  jmpr cc_UC,0x09fe1e
09fd48  caseD_5: cmpb RL7,0x5170
09fd4c  jmpr cc_C,0x09fe1e
09fd4e  calls 0x09f7c8
09fd52  mov r12,r8
09fd54  mov r13,#0x513e
09fd58  movbz r14,0x5170
09fd5c  calla cc_UC,0x09fe48
09fd60  movb [r9],0x5170
09fd64  movb RL6,#0x1
09fd66  jmpr cc_UC,0x09fe1e
09fd68  caseD_6: cmpb RL7,0x519e
09fd6c  jmpr cc_C,0x09fe1e
09fd6e  calls 0x09f7c8
09fd72  mov r12,r8
09fd74  mov r13,#0x5172
09fd78  movbz r14,0x519e
09fd7c  calla cc_UC,0x09fe48
09fd80  movb [r9],0x519e
09fd84  movb RL6,#0x1
09fd86  jmpr cc_UC,0x09fe1e
09fd88  caseD_7: cmpb RL7,0x51b4
09fd8c  jmpr cc_C,0x09fe1e
09fd8e  calls 0x09f7c8
09fd92  mov r12,r8
09fd94  mov r13,#0x51a0
09fd98  movbz r14,0x51b4
09fd9c  calla cc_UC,0x09fe48
09fda0  movb [r9],0x51b4
09fda4  movb RL6,#0x1
09fda6  jmpr cc_UC,0x09fe1e
09fda8  caseD_8: cmpb RL7,0x51e0
09fdac  jmpr cc_C,0x09fe1e
09fdae  calls 0x09f7c8
09fdb2  mov r12,r8
09fdb4  mov r13,#0x51b6
09fdb8  movbz r14,0x51e0
09fdbc  calla cc_UC,0x09fe48
09fdc0  movb [r9],0x51e0
09fdc4  movb RL6,#0x1
09fdc6  jmpr cc_UC,0x09fe1e
09fdc8  caseD_9: cmpb RL7,0x523e
09fdcc  jmpr cc_C,0x09fe1e
09fdce  calls 0x09f7c8
09fdd2  mov r12,r8
09fdd4  mov r13,#0x51e2
09fdd8  movbz r14,0x523e
09fddc  calla cc_UC,0x09fe48
09fde0  movb [r9],0x523e
09fde4  movb RL6,#0x1
09fde6  jmpr cc_UC,0x09fe1e
09fde8  caseD_d: cmpb RL7,0x5262
09fdec  jmpr cc_C,0x09fe1e
09fdee  calls 0x09f7c8
09fdf2  mov r12,r8
09fdf4  mov r13,#0x5240
09fdf8  movbz r14,0x5262
09fdfc  calla cc_UC,0x09fe48
09fe00  movb [r9],0x5262
09fe04  movb RL6,#0x1
09fe06  jmpr cc_UC,0x09fe1e
09fe08  LAB_09fe08: mov r12,#0xc207
09fe0c  mov r13,#0x1d
09fe10  mov r14,r8
09fe12  calla cc_UC,0x09fe2c
09fe16  movb RL4,#0x1d
09fe1a  movb [r9],RL4
09fe1c  movb RL6,#0x1
09fe1e  caseD_a: movb RL4,RL6
09fe20  mov r6,[r0+]
09fe22  mov r7,[r0+]
09fe24  mov r8,[r0+]
09fe26  mov r9,[r0+]
09fe28  add r0,#0x2
09fe2a  rets
*/
