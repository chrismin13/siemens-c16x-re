// diag_svc_3b @ 0b7faa  (808 bytes)

/* Tester service $3B, write a data item. Looks up the number in table 0x914E8 (18-byte rows:
   number, needs security, length, type, allowed engine states, handler, RAM address, handler
   afterwards; items 10, 11, 24, 26, 41, 63, 90, 98, 99, A0, A8, AA, 2E, B9). Type: low digit 1 =
   into RAM, 2 = into RAM and at once into the adaptation memory (0e0022), 4 = straight into flash
   (0dfa30); high digit 1 = copy, 2 = through the handler. Writing flash is answered with 78 (wait)
   first and done on the next pass. NRC 31 unknown item or no security, 12 length, 22 engine state,
   40 flash error. Copying into RAM also asks for a save at key-off (FD16.1) */

void diag_svc_3b(void)

{
  short sVar1;
  byte *pbVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar5;
  
  v_diag_nrc = 0x31;
  bVar5 = 0;
  do {
    uVar4 = (ushort)bVar5 * 0x12;
    if (*(char *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000) == *(char *)((uint3)uVar4 + 0x914e8))
    {
      if (((*(char *)((uint3)uVar4 + 0x914e9) == '\0') || (DAT_003d00 == -1)) ||
         ((v_diag_sec_state & 4) != 0)) {
        pbVar2 = (byte *)(uVar4 + 0x94ea);
        if (*(byte *)((uint3)((ushort)pbVar2 & 0x3fff) + 0x70000) + 2 == v_diag_len) {
          uVar3 = uVar4 + 0x94eb;
          bVar5 = *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) & 0xf;
          if (bVar5 == 1) {
            if (((*(byte *)((uint3)uVar4 + 0x914ec) & v_eng_flags) == 0) &&
               (v_crk_sync_state != '\x05')) goto LAB_0b828a;
            v_diag_req_ptr = v_diag_req_ptr + 1;
            v_diag_nrc = 0;
            v_diag_len = 2;
            if ((*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) & 0xf0) == 0x10) {
              DAT_00fd16 = DAT_00fd16 | 2;
              sVar1 = *(short *)((uint3)uVar4 + 0x914f2);
              uVar4 = *(ushort *)((uint3)uVar4 + 0x914f4);
              bVar5 = 0;
              if (*(char *)((uint3)((ushort)pbVar2 & 0x3fff) + 0x70000) != '\0') {
                do {
                  uVar3 = v_diag_req_ptr & 0x3fff;
                  v_diag_req_ptr = v_diag_req_ptr + 1;
                  *(undefined1 *)((uint3)(sVar1 + (ushort)bVar5) + (uint3)uVar4 * 0x4000) =
                       *(undefined1 *)((uint3)uVar3 + 0x70000);
                  bVar5 = bVar5 + 1;
                } while (bVar5 < *pbVar2);
              }
            }
            else {
              sys_call_far_r4r5();
            }
            v_diag_req_ptr = DAT_00f424;
          }
          else if (bVar5 == 2) {
            if ((v_crk_sync_state == '\0') || (v_crk_sync_state == '\x05')) {
              if (((DAT_00fd02 & 4) == 0) || ((DAT_00fd02 & 8) != 0)) {
                v_diag_req_ptr = v_diag_req_ptr + 1;
                if ((*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) & 0xf0) == 0x10) {
                  sVar1 = *(short *)((uint3)uVar4 + 0x914f2);
                  uVar4 = *(ushort *)((uint3)uVar4 + 0x914f4);
                  bVar5 = 0;
                  if (*(char *)((uint3)((ushort)pbVar2 & 0x3fff) + 0x70000) != '\0') {
                    do {
                      uVar3 = v_diag_req_ptr & 0x3fff;
                      v_diag_req_ptr = v_diag_req_ptr + 1;
                      *(undefined1 *)((uint3)(sVar1 + (ushort)bVar5) + (uint3)uVar4 * 0x4000) =
                           *(undefined1 *)((uint3)uVar3 + 0x70000);
                      bVar5 = bVar5 + 1;
                    } while (bVar5 < *pbVar2);
                  }
                }
                else {
                  sys_call_far_r4r5();
                }
LAB_0b826c:
                v_diag_req_ptr = DAT_00f424;
                DAT_00f424 = DAT_00f424 + v_diag_len;
                DAT_00fd02 = DAT_00fd02 & 0xfff7 | 4;
                v_diag_nrc = 0x78;
              }
              else {
                sys_wdm_shutdown_req();
                if (v_wdm_shutdown_state == 1) {
LAB_0b82be:
                  DAT_00fd02 = DAT_00fd02 | 0x40;
                }
                else {
                  DAT_00fd16 = DAT_00fd16 | 2;
                  PSW = PSW & 0xf7ff;
                  io_adc_stop();
                  io_pwm_stop();
                  if ((DAT_00fd48 & 0x20) == 0) {
                    v_nvm_reset_mask_a = 0;
                    v_nvm_reset_mask_b = 0;
                  }
                  nvm_blk_write(0x2dce,0x24,0);
                  DAT_00fd48 = DAT_00fd48 & 0xffdf;
                  io_pwm_init();
                  sys_hw_resume();
                  DAT_00fd02 = DAT_00fd02 & 0xfff3;
                  if ((v_nvm_flags & 0x80) == 0) {
                    nvm_blk_find(0x2dce,0x24);
                    if (((v_nvm_flags & 0x10) == 0) || ((v_nvm_flags & 0x40) != 0)) {
                      v_nvm_reset_mask_a = 0xffff;
                      v_nvm_reset_mask_b = 0xffff;
                      v_nvm_blk_base = 0x4010;
                      v_nvm_blk_base_hi = 0;
                    }
                    else {
                      v_nvm_reset_mask_a = 0;
                      v_nvm_reset_mask_b = 0;
                      v_nvm_blk_base = v_nvm_slot_ptr | v_nvm_slot_page << 0xe;
                      v_nvm_blk_base_hi = v_nvm_slot_page >> 2;
                    }
                    v_diag_nrc = 0;
                    v_diag_len = 2;
                  }
                  else {
                    v_diag_nrc = 0x40;
                  }
                  if (*(short *)((uint3)(uVar4 + 0x94f6 & 0x3fff) + 0x70000) != 0 ||
                      *(short *)((uint3)(uVar4 + 0x94f8 & 0x3fff) + 0x70000) != 0) {
                    sys_call_far_r4r5();
                  }
LAB_0b8242:
                  DAT_00f424 = v_diag_req_ptr;
                }
              }
            }
            else {
LAB_0b828a:
              v_diag_nrc = 0x22;
            }
          }
          else if (bVar5 == 4) {
            if ((v_crk_sync_state == '\0') || (v_crk_sync_state == '\x05')) {
              if (((DAT_00fd02 & 4) != 0) && ((DAT_00fd02 & 8) == 0)) {
                sys_wdm_shutdown_req();
                if (v_wdm_shutdown_state == 1) goto LAB_0b82be;
                DAT_00fd16 = DAT_00fd16 | 2;
                PSW = PSW & 0xf7ff;
                io_adc_stop();
                io_pwm_stop();
                v_flash_unlock_keys = 0x53;
                DAT_00f3b7 = 0xac;
                DAT_00f3b8 = 0xca;
                DAT_00f3b9 = 0x35;
                v_diag_req_ptr = v_diag_req_ptr + 1;
                nvm_flash_write(*(ushort *)((uint3)uVar4 + 0x914f2) |
                                *(ushort *)((uint3)uVar4 + 0x914f4) << 0xe,
                                *(ushort *)((uint3)uVar4 + 0x914f4) >> 2,v_diag_req_ptr,
                                *(undefined1 *)((uint3)((ushort)pbVar2 & 0x3fff) + 0x70000));
                io_pwm_init();
                sys_hw_resume();
                DAT_00fd02 = DAT_00fd02 & 0xfff3;
                if ((v_nvm_flags & 0x80) == 0) {
                  v_diag_nrc = 0;
                  v_diag_len = 2;
                }
                else {
                  v_diag_nrc = 0x40;
                }
                goto LAB_0b8242;
              }
              goto LAB_0b826c;
            }
            goto LAB_0b828a;
          }
        }
        else {
          v_diag_nrc = 0x12;
        }
      }
LAB_0b82c0:
      bVar5 = 0xff;
    }
    else {
      if (*(char *)((uint3)uVar4 + 0x914e8) == -1) goto LAB_0b82c0;
      bVar5 = bVar5 + 1;
    }
    if (bVar5 == 0xff) {
      return;
    }
  } while( true );
}


/* ---- disassembly ----
0b7faa  mov [-r0],r9
0b7fac  mov [-r0],r8
0b7fae  movb RL1,#0x31
0b7fb2  movb 0xf435,RL1
0b7fb6  movb RL2,#0x0
0b7fb8  LAB_0b7fb8: movbz r8,RL2
0b7fba  mov r9,r8
0b7fbc  shl r8,#0x3
0b7fbe  add r8,r9
0b7fc0  shl r8,#0x1
0b7fc2  movb RL1,[r8+#0x94e8]
0b7fc6  mov r9,0xf422
0b7fca  movb RL3,[r9]
0b7fcc  cmpb RL3,RL1
0b7fce  jmpa cc_NE,0x0b82b4
0b7fd2  movb RL1,[r8+#0x94e9]
0b7fd6  jmpr cc_EQ,0x0b7ff2
0b7fd8  extp 0x0, #0x1
0b7fdc  movb RL1,0x3d00
0b7fe0  cmpb RL1,#0xff
0b7fe4  jmpr cc_EQ,0x0b7ff2
0b7fe6  movb RL2,0xf433
0b7fea  jb r2.0x2,0x0b7ff2
0b7fee  jmpa cc_UC,0x0b82c0
0b7ff2  LAB_0b7ff2: mov r9,#0x94ea
0b7ff6  add r9,r8
0b7ff8  movb RL1,[r9]
0b7ffa  movbz r12,RL1
0b7ffc  add r12,#0x2
0b7ffe  cmp r12,0xf428
0b8002  jmpa cc_NE,0x0b8294
0b8006  mov r12,#0x94eb
0b800a  add r12,r8
0b800c  movb RL1,[r12]
0b800e  andb RL1,#0xf
0b8012  cmpb RL1,#0x1
0b8014  jmpr cc_EQ,0x0b8024
0b8016  cmpb RL1,#0x2
0b8018  jmpr cc_EQ,0x0b8094
0b801a  cmpb RL1,#0x4
0b801c  jmpa cc_EQ,0x0b81aa
0b8020  jmpa cc_UC,0x0b82c0
0b8024  LAB_0b8024: movb RL1,[r8+#0x94ec]
0b8028  movbz r13,RL1
0b802a  and r13,0xfdbe
0b802e  jmpr cc_NE,0x0b803a
0b8030  movb RL1,0xf3be
0b8034  cmpb RL1,#0x5
0b8036  jmpa cc_NE,0x0b828a
0b803a  LAB_0b803a: mov r13,0xf422
0b803e  add r13,#0x1
0b8040  mov 0xf422,r13
0b8044  movb 0xf435,0xff1c
0b8048  mov r14,#0x2
0b804a  mov 0xf428,r14
0b804e  movb RL1,[r12]
0b8050  movbz r12,RL1
0b8052  and r12,#0xfff0
0b8056  cmp r12,#0x10
0b805a  jmpa cc_NE,0x0b829e
0b805e  bset 0xfd16.0x1
0b8060  mov r12,[r8+#0x94f2]
0b8064  mov r13,[r8+#0x94f4]
0b8068  movb RL1,#0x0
0b806a  movb RL2,[r9]
0b806c  cmpb RL2,#0x0
0b806e  jmpa cc_ULE,0x0b82aa
0b8072  LAB_0b8072: mov r8,0xf422
0b8076  movb RL2,[r8+]
0b8078  mov 0xf422,r8
0b807c  movbz r14,RL1
0b807e  mov r15,r12
0b8080  mov r3,r13
0b8082  add r15,r14
0b8084  extp r3, #0x1
0b8086  movb [r15],RL2
0b8088  addb RL1,#0x1
0b808a  mov r2,r9
0b808c  cmpb RL1,[r2]
0b808e  jmpr cc_C,0x0b8072
0b8090  jmpa cc_UC,0x0b82aa
0b8094  LAB_0b8094: movb RL1,0xf3be
0b8098  jmpr cc_EQ,0x0b80a0
0b809a  cmpb RL1,#0x5
0b809c  jmpa cc_NE,0x0b828a
0b80a0  LAB_0b80a0: jnb 0xfd02.0x2,0x0b816c
0b80a4  jb 0xfd02.0x3,0x0b816c
0b80a8  calls 0x09a2be
0b80ac  mov r9,0xf3b2
0b80b0  cmp r9,#0x1
0b80b2  jmpa cc_EQ,0x0b82be
0b80b6  bset 0xfd16.0x1
0b80b8  bclr 0xff10.0xb
0b80ba  calls 0x094166
0b80be  calls 0x097e76
0b80c2  jb 0xfd48.0x5,0x0b80ce
0b80c6  mov 0xe776,0xff1c
0b80ca  mov 0xe778,0xff1c
0b80ce  LAB_0b80ce: mov r12,#0x2dce
0b80d2  mov r13,#0x24
0b80d6  mov r14,#0x0
0b80d8  calls 0x0e0022
0b80dc  bclr 0xfd48.0x5
0b80de  calls 0x097c86
0b80e2  calls 0x097ada
0b80e6  bclr 0xfd02.0x2
0b80e8  bclr 0xfd02.0x3
0b80ea  jnb 0xfd84.0x7,0x0b80f8
0b80ee  movb RL1,#0x40
0b80f2  movb 0xf435,RL1
0b80f6  jmpr cc_UC,0x0b814e
0b80f8  LAB_0b80f8: mov r12,#0x2dce
0b80fc  mov r13,#0x24
0b8100  calls 0x0e047e
0b8104  jnb 0xfd84.0x4,0x0b812e
0b8108  jb 0xfd84.0x6,0x0b812e
0b810c  mov 0xe776,0xff1c
0b8110  mov 0xe778,0xff1c
0b8114  mov r9,0xf68e
0b8118  mov r12,0xf690
0b811c  mov r13,r12
0b811e  shl r13,#0xe
0b8120  or r9,r13
0b8122  shr r12,#0x2
0b8124  mov 0xe76e,r9
0b8128  mov 0xe770,r12
0b812c  jmpr cc_UC,0x0b8144
0b812e  LAB_0b812e: mov 0xe776,0xff1e
0b8132  mov 0xe778,0xff1e
0b8136  mov r9,#0x4010
0b813a  mov r12,#0x0
0b813c  mov 0xe76e,r9
0b8140  mov 0xe770,r12
0b8144  LAB_0b8144: movb 0xf435,0xff1c
0b8148  mov r9,#0x2
0b814a  mov 0xf428,r9
0b814e  LAB_0b814e: mov r12,#0x94f6
0b8152  add r12,r8
0b8154  mov r8,[r12]
0b8156  mov r9,[r12+#0x2]
0b815a  or r8,r9
0b815c  jmpa cc_EQ,0x0b8242
0b8160  mov r4,[r12+]
0b8162  mov r5,[r12]
0b8164  calls 0x0bfff8
0b8168  jmpa cc_UC,0x0b8242
0b816c  LAB_0b816c: mov r13,0xf422
0b8170  add r13,#0x1
0b8172  mov 0xf422,r13
0b8176  movb RL1,[r12]
0b8178  movbz r12,RL1
0b817a  and r12,#0xfff0
0b817e  cmp r12,#0x10
0b8182  jmpr cc_NE,0x0b819a
0b8184  mov r12,[r8+#0x94f2]
0b8188  mov r13,[r8+#0x94f4]
0b818c  movb RL1,#0x0
0b818e  movb RL2,[r9]
0b8190  cmpb RL2,#0x0
0b8192  jmpa cc_ULE,0x0b826c
0b8196  jmpa cc_UC,0x0b824e
0b819a  LAB_0b819a: mov r4,[r8+#0x94ee]
0b819e  mov r5,[r8+#0x94f0]
0b81a2  calls 0x0bfff8
0b81a6  jmpa cc_UC,0x0b826c
0b81aa  LAB_0b81aa: movb RL1,0xf3be
0b81ae  jmpr cc_EQ,0x0b81b6
0b81b0  cmpb RL1,#0x5
0b81b2  jmpa cc_NE,0x0b828a
0b81b6  LAB_0b81b6: jnb 0xfd02.0x2,0x0b826c
0b81ba  jb 0xfd02.0x3,0x0b826c
0b81be  calls 0x09a2be
0b81c2  mov r12,0xf3b2
0b81c6  cmp r12,#0x1
0b81c8  jmpa cc_EQ,0x0b82be
0b81cc  bset 0xfd16.0x1
0b81ce  bclr 0xff10.0xb
0b81d0  calls 0x094166
0b81d4  calls 0x097e76
0b81d8  movb RL1,#0x53
0b81dc  movb 0xf3b6,RL1
0b81e0  movb RL2,#0xac
0b81e4  movb 0xf3b7,RL2
0b81e8  movb RL3,#0xca
0b81ec  movb 0xf3b8,RL3
0b81f0  movb RL4,#0x35
0b81f4  movb 0xf3b9,RL4
0b81f8  mov r12,0xf422
0b81fc  add r12,#0x1
0b81fe  mov 0xf422,r12
0b8202  mov r12,[r8+#0x94f2]
0b8206  mov r13,[r8+#0x94f4]
0b820a  mov r8,r13
0b820c  shl r8,#0xe
0b820e  or r12,r8
0b8210  shr r13,#0x2
0b8212  mov r14,0xf422
0b8216  movb RL5,[r9]
0b8218  movbz r15,RL5
0b821a  calls 0x0dfa30
0b821e  calls 0x097c86
0b8222  calls 0x097ada
0b8226  bclr 0xfd02.0x2
0b8228  bclr 0xfd02.0x3
0b822a  jnb 0xfd84.0x7,0x0b8238
0b822e  movb RL1,#0x40
0b8232  movb 0xf435,RL1
0b8236  jmpr cc_UC,0x0b8242
0b8238  LAB_0b8238: movb 0xf435,0xff1c
0b823c  mov r8,#0x2
0b823e  mov 0xf428,r8
0b8242  LAB_0b8242: mov r8,0xf422
0b8246  mov 0xf424,r8
0b824a  jmpa cc_UC,0x0b82c0
0b824e  LAB_0b824e: mov r8,0xf422
0b8252  movb RL2,[r8+]
0b8254  mov 0xf422,r8
0b8258  movbz r14,RL1
0b825a  mov r15,r12
0b825c  mov r3,r13
0b825e  add r15,r14
0b8260  extp r3, #0x1
0b8262  movb [r15],RL2
0b8264  addb RL1,#0x1
0b8266  mov r2,r9
0b8268  cmpb RL1,[r2]
0b826a  jmpr cc_C,0x0b824e
0b826c  LAB_0b826c: mov r8,0xf424
0b8270  mov 0xf422,r8
0b8274  add r8,0xf428
0b8278  mov 0xf424,r8
0b827c  bset 0xfd02.0x2
0b827e  bclr 0xfd02.0x3
0b8280  movb RL1,#0x78
0b8284  movb 0xf435,RL1
0b8288  jmpr cc_UC,0x0b82c0
0b828a  LAB_0b828a: movb RL1,#0x22
0b828e  movb 0xf435,RL1
0b8292  jmpr cc_UC,0x0b82c0
0b8294  LAB_0b8294: movb RL1,#0x12
0b8298  movb 0xf435,RL1
0b829c  jmpr cc_UC,0x0b82c0
0b829e  LAB_0b829e: mov r4,[r8+#0x94ee]
0b82a2  mov r5,[r8+#0x94f0]
0b82a6  calls 0x0bfff8
0b82aa  LAB_0b82aa: mov r8,0xf424
0b82ae  mov 0xf422,r8
0b82b2  jmpr cc_UC,0x0b82c0
0b82b4  LAB_0b82b4: cmpb RL1,#0xff
0b82b8  jmpr cc_EQ,0x0b82c0
0b82ba  addb RL2,#0x1
0b82bc  jmpr cc_UC,0x0b82c4
0b82be  LAB_0b82be: bset 0xfd02.0x6
0b82c0  LAB_0b82c0: movb RL2,#0xff
0b82c4  LAB_0b82c4: cmpb RL2,#0xff
0b82c8  jmpa cc_NE,0x0b7fb8
0b82cc  mov r8,[r0+]
0b82ce  mov r9,[r0+]
0b82d0  rets
*/
