// diag_svc_a5 @ 0b873a  (216 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Tester service $A5, start of programming. Needs $28 first (FD02.15, set at 0addc8), else NRC 22.
   01 or 02: accepted when 0xF3BE is 0 or 5 (engine at rest), kept in F445. 03 needs 01 or 02 before
   it: the first pass asks the monitoring chip to stop (09a2be), later the ECU stops its normal work
   (0dfa10) and jumps into the boot program through the pointer at 0x00200. NRC 12 for a wrong
   length or order. Never returns to the running program after 03 */

void diag_svc_a5(void)

{
  char cVar1;
  
  if (v_diag_len != 2) {
    if (((DAT_00fd02 & 4) != 0) && ((DAT_00fd02 & 8) != 0)) {
      DAT_00fd02 = DAT_00fd02 & 0xfff3;
    }
    v_diag_nrc = 0x12;
    return;
  }
  if ((DAT_00fd02 & 0x8000) != 0) {
    cVar1 = *(char *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000);
    if ((cVar1 == '\x01') || (cVar1 == '\x02')) {
      if ((v_crk_sync_state == '\0') || (v_crk_sync_state == '\x05')) {
        v_diag_len = 1;
        v_diag_nrc = 0;
      }
      else {
        v_diag_nrc = 0x22;
      }
      DAT_00f445 = *(undefined1 *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000);
      return;
    }
    if (cVar1 == '\x03') {
      if ((DAT_00f445 == '\x01') || (DAT_00f445 == '\x02')) {
        if (((DAT_00fd02 & 4) != 0) && ((DAT_00fd02 & 8) != 0)) {
          sys_wdm_shutdown_req();
          if (v_wdm_shutdown_state == 1) {
            return;
          }
          DAT_00fd02 = DAT_00fd02 & 0xfff3;
          DAT_00f445 = *(undefined1 *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000);
          sys_reprog_enter();
          DAT_00fd00 = DAT_00fd00 | 0x10;
          DAT_00fd02 = DAT_00fd02 | 0x2000;
          DAT_00c17c = DAT_00f42e;
          sys_call_far_r4r5();
          return;
        }
        sys_wdm_shutdown_req();
        DAT_00fd02 = DAT_00fd02 | 0xc;
        return;
      }
    }
    else {
      DAT_00f445 = *(char *)((uint3)(v_diag_req_ptr & 0x3fff) + 0x70000);
    }
  }
  if (((DAT_00fd02 & 4) != 0) && ((DAT_00fd02 & 8) != 0)) {
    DAT_00fd02 = DAT_00fd02 & 0xfff3;
  }
  v_diag_nrc = 0x22;
  return;
}


/* ---- disassembly ----
0b873a  mov r12,0xf428
0b873e  cmp r12,#0x2
0b8740  jmpa cc_NE,0x0b87fc
0b8744  jnb 0xfd02.0xf,0x0b87e6
0b8748  mov r13,0xf422
0b874c  movb RL1,[r13]
0b874e  cmpb RL1,#0x1
0b8750  jmpr cc_EQ,0x0b875e
0b8752  cmpb RL1,#0x2
0b8754  jmpr cc_EQ,0x0b875e
0b8756  cmpb RL1,#0x3
0b8758  jmpr cc_EQ,0x0b8786
0b875a  jmpa cc_UC,0x0b87de
0b875e  LAB_0b875e: movb RL1,0xf3be
0b8762  jmpr cc_EQ,0x0b8768
0b8764  cmpb RL1,#0x5
0b8766  jmpr cc_NE,0x0b8774
0b8768  LAB_0b8768: mov r12,#0x1
0b876a  mov 0xf428,r12
0b876e  movb 0xf435,0xff1c
0b8772  jmpr cc_UC,0x0b877c
0b8774  LAB_0b8774: movb RL1,#0x22
0b8778  movb 0xf435,RL1
0b877c  LAB_0b877c: mov r12,0xf422
0b8780  movb 0xf445,[r12]
0b8784  rets
0b8786  LAB_0b8786: movb RL1,0xf445
0b878a  cmpb RL1,#0x1
0b878c  jmpr cc_EQ,0x0b8792
0b878e  cmpb RL1,#0x2
0b8790  jmpr cc_NE,0x0b87e6
0b8792  LAB_0b8792: jnb 0xfd02.0x2,0x0b87d4
0b8796  jnb 0xfd02.0x3,0x0b87d4
0b879a  calls 0x09a2be
0b879e  mov r12,0xf3b2
0b87a2  cmp r12,#0x1
0b87a4  jmpr cc_EQ,0x0b8810
0b87a6  bclr 0xfd02.0x2
0b87a8  bclr 0xfd02.0x3
0b87aa  mov r13,0xf422
0b87ae  movb 0xf445,[r13]
0b87b2  calls 0x0dfa10
0b87b6  bset 0xfd00.0x4
0b87b8  bset 0xfd02.0xd
0b87ba  mov r12,0xf42e
0b87be  mov 0xc17c,r12
0b87c2  extp 0x0, #0x2
0b87c6  mov r4,0x200
0b87ca  mov r5,0x202
0b87ce  calls 0x0bfff8
0b87d2  rets
0b87d4  LAB_0b87d4: calls 0x09a2be
0b87d8  bset 0xfd02.0x2
0b87da  bset 0xfd02.0x3
0b87dc  rets
0b87de  LAB_0b87de: mov r12,0xf422
0b87e2  movb 0xf445,[r12]
0b87e6  LAB_0b87e6: jnb 0xfd02.0x2,0x0b87f2
0b87ea  jnb 0xfd02.0x3,0x0b87f2
0b87ee  bclr 0xfd02.0x2
0b87f0  bclr 0xfd02.0x3
0b87f2  LAB_0b87f2: movb RL1,#0x22
0b87f6  movb 0xf435,RL1
0b87fa  rets
0b87fc  LAB_0b87fc: jnb 0xfd02.0x2,0x0b8808
0b8800  jnb 0xfd02.0x3,0x0b8808
0b8804  bclr 0xfd02.0x2
0b8806  bclr 0xfd02.0x3
0b8808  LAB_0b8808: movb RL1,#0x12
0b880c  movb 0xf435,RL1
0b8810  LAB_0b8810: rets
*/
