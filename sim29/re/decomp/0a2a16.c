// kwp_dispatch_task @ 0a2a16  (318 bytes)

/* Task 0x20 (Q1 from 0x7E0 0a2c2a & 0x7DF 0a2c5c) KWP2000/OBD-II master dispatcher: scans 30-entry
   service table 0x91866 (SIDs $10..$B1 + OBD $01..$09), checks length/session/security, handles
   active routine busy ($21/$78), sends response via 0a2b54 */

void kwp_dispatch_task(void)

{
  ushort uVar1;
  byte bVar2;
  char cVar3;
  char cVar4;
  undefined2 uVar5;
  short sVar6;
  ushort uVar7;
  short sVar8;
  byte bVar9;
  
  cVar3 = v_obd_isotp_busy;
  if (cVar3 != '\0') {
    v_isotp_state = 0;
    return;
  }
  uVar1 = v_kwp_flags;
  if ((uVar1 & 2) == 0) {
    uVar5 = v_kwp_buf_ptr;
    v_kwp_rx_ptr_sav = uVar5;
    uVar1 = v_kwp_buf_ptr;
    v_kwp_req_sid = *(undefined1 *)((uint3)(uVar1 & 0x3fff) + 0xf0000);
    uVar1 = v_kwp_flags;
    v_kwp_flags = uVar1 & 0xffdf;
    uVar1 = v_kwp_flags;
    if ((uVar1 & 0x80) == 0) {
      bVar9 = 0;
      v_kwp_nrc = 0x11;
      do {
        uVar1 = (ushort)bVar9 * 10;
        cVar3 = v_kwp_req_sid;
        if (*(char *)((uint3)uVar1 + 0x91866) == cVar3) {
          uVar7 = v_kwp_msg_len;
          if ((*(byte *)((uint3)(uVar1 + 0x5867 & 0x3fff) + 0xf0000) == uVar7) ||
             (*(char *)((uint3)(uVar1 + 0x5867 & 0x3fff) + 0xf0000) == '\0')) {
            uVar7 = v_kwp_session_mask;
            if ((*(ushort *)((uint3)uVar1 + 0x91868) & uVar7) == 0) {
              v_kwp_nrc = 0x22;
            }
            else {
              bVar2 = v_kwp_sec_mask;
              if ((*(byte *)((uint3)uVar1 + 0x9186a) & bVar2) == 0) {
                v_kwp_nrc = 0x33;
              }
              else {
                v_kwp_nrc = 0xff;
                sys_call_far_r4r5();
              }
            }
          }
          else {
            v_kwp_nrc = 0x12;
          }
        }
        else {
          bVar9 = bVar9 + 1;
        }
      } while ((bVar9 < 0x1e) && (cVar3 = v_kwp_nrc, cVar3 == '\x11'));
    }
    else {
      cVar3 = v_kwp_req_sid;
      cVar4 = v_kwp_pend_sid;
      if (cVar3 == cVar4) {
        sVar6 = v_kwp_buf_ptr;
        cVar3 = v_kwp_pend_sub;
        if (*(char *)((uint3)(sVar6 + 1U & 0x3fff) + 0xf0000) == cVar3) {
          sVar6 = v_kwp_pend_cb_off;
          sVar8 = v_kwp_pend_cb_seg;
          if (sVar6 != 0 || sVar8 != 0) {
            uVar5 = v_kwp_pend_cb_off;
            sys_call_far_r4r5();
          }
          cVar3 = v_kwp_nrc;
          if (cVar3 == '#') {
            v_kwp_nrc = 0x78;
          }
          else {
            uVar1 = v_kwp_flags;
            v_kwp_flags = uVar1 & 0xff7f;
            v_kwp_pend_cb_off = 0;
            v_kwp_pend_cb_seg = 0;
          }
          goto LAB_0a2b3c;
        }
      }
      v_kwp_nrc = 0x21;
    }
  }
  else {
    v_kwp_nrc = 0x10;
  }
LAB_0a2b3c:
  uVar1 = v_kwp_flags;
  if ((uVar1 & 0x800) == 0) {
    kwp_resp_send();
  }
  else {
    uVar1 = v_kwp_flags;
    v_kwp_flags = uVar1 & 0xf7ff;
  }
  return;
}


/* ---- disassembly ----
0a2a16  mov [-r0],r7
0a2a18  mov [-r0],r6
0a2a1a  movb RL4,0xe1ed
0a2a1e  cmpb RL4,#0x0
0a2a20  jmpa cc_NE,0x0a2b4a
0a2a24  jnb 0xfd06.0x1,0x0a2a2c
0a2a28  jmpa cc_UC,0x0a2b34
0a2a2c  LAB_0a2a2c: mov r4,0xc0f6
0a2a30  mov 0xc0f4,r4
0a2a34  mov r5,0xc0f6
0a2a38  movb 0xc05d,[r5]
0a2a3c  bclr 0xfd06.0x5
0a2a3e  jb 0xfd06.0x7,0x0a2ad8
0a2a42  movb RL6,#0x0
0a2a44  movb RL4,#0x11
0a2a48  movb 0xc061,RL4
0a2a4c  LAB_0a2a4c: movbz r4,RL6
0a2a4e  mov r7,r4
0a2a50  shl r7,#0x2
0a2a52  add r7,r4
0a2a54  shl r7,#0x1
0a2a56  movb RL4,[r7+#0x5866]
0a2a5a  cmpb RL4,0xc05d
0a2a5e  jmpr cc_NE,0x0a2ac2
0a2a60  mov r1,#0x5867
0a2a64  add r1,r7
0a2a66  movb RL4,[r1]
0a2a68  movbz r4,RL4
0a2a6a  cmp r4,0xc0fc
0a2a6e  jmpr cc_EQ,0x0a2a76
0a2a70  movb RL4,[r1]
0a2a72  cmpb RL4,#0x0
0a2a74  jmpr cc_NE,0x0a2ab8
0a2a76  LAB_0a2a76: mov r4,[r7+#0x5868]
0a2a7a  and r4,0xc108
0a2a7e  cmp r4,#0x0
0a2a80  jmpr cc_EQ,0x0a2aae
0a2a82  movb RL4,[r7+#0x586a]
0a2a86  movbz r4,RL4
0a2a88  movbz r5,0xc05c
0a2a8c  and r4,r5
0a2a8e  cmp r4,#0x0
0a2a90  jmpr cc_EQ,0x0a2aa4
0a2a92  movb 0xc061,0xff1e
0a2a96  mov r4,[r7+#0x586c]
0a2a9a  mov r5,[r7+#0x586e]
0a2a9e  calls 0x0df536
0a2aa2  jmpr cc_UC,0x0a2ac4
0a2aa4  LAB_0a2aa4: movb RL4,#0x33
0a2aa8  movb 0xc061,RL4
0a2aac  jmpr cc_UC,0x0a2ac4
0a2aae  LAB_0a2aae: movb RL4,#0x22
0a2ab2  movb 0xc061,RL4
0a2ab6  jmpr cc_UC,0x0a2ac4
0a2ab8  LAB_0a2ab8: movb RL4,#0x12
0a2abc  movb 0xc061,RL4
0a2ac0  jmpr cc_UC,0x0a2ac4
0a2ac2  LAB_0a2ac2: addb RL6,#0x1
0a2ac4  LAB_0a2ac4: movbz r4,RL6
0a2ac6  cmp r4,#0x1e
0a2aca  jmpr cc_NC,0x0a2b3c
0a2acc  movb RL4,0xc061
0a2ad0  cmpb RL4,#0x11
0a2ad4  jmpr cc_EQ,0x0a2a4c
0a2ad6  jmpr cc_UC,0x0a2b3c
0a2ad8  LAB_0a2ad8: movb RL4,0xc05d
0a2adc  cmpb RL4,0xc05e
0a2ae0  jmpr cc_NE,0x0a2b2a
0a2ae2  mov r4,0xc0f6
0a2ae6  movb RL5,[r4+#0x1]
0a2aea  cmpb RL5,0xc05f
0a2aee  jmpr cc_NE,0x0a2b2a
0a2af0  mov r5,0xc10a
0a2af4  or r5,0xc10c
0a2af8  jmpr cc_EQ,0x0a2b06
0a2afa  mov r4,0xc10a
0a2afe  mov r5,0xc10c
0a2b02  calls 0x0df536
0a2b06  LAB_0a2b06: movb RL4,0xc061
0a2b0a  cmpb RL4,#0x23
0a2b0e  jmpr cc_NE,0x0a2b1a
0a2b10  movb RL5,#0x78
0a2b14  movb 0xc061,RL5
0a2b18  jmpr cc_UC,0x0a2b3c
0a2b1a  LAB_0a2b1a: bclr 0xfd06.0x7
0a2b1c  mov r4,#0x0
0a2b1e  mov r5,#0x0
0a2b20  mov 0xc10a,r4
0a2b24  mov 0xc10c,r5
0a2b28  jmpr cc_UC,0x0a2b3c
0a2b2a  LAB_0a2b2a: movb RL4,#0x21
0a2b2e  movb 0xc061,RL4
0a2b32  jmpr cc_UC,0x0a2b3c
0a2b34  LAB_0a2b34: movb RL4,#0x10
0a2b38  movb 0xc061,RL4
0a2b3c  LAB_0a2b3c: jb 0xfd06.0xb,0x0a2b46
0a2b40  calls 0x0a2b54
0a2b44  jmpr cc_UC,0x0a2b4e
0a2b46  LAB_0a2b46: bclr 0xfd06.0xb
0a2b48  jmpr cc_UC,0x0a2b4e
0a2b4a  LAB_0a2b4a: mov 0xc102,0xff1c
0a2b4e  LAB_0a2b4e: mov r6,[r0+]
0a2b50  mov r7,[r0+]
0a2b52  rets
*/
