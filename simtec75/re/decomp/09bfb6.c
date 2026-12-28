// can2_nm_sm @ 09bfb6  (180 bytes)

/* WARNING: Removing unreachable block (ram,0x09c004) */
/* CAN2 (chassis bus) network manager, state 0xFB74: 0 off, 0x20 running, 0x30 bus-off. Code 0x2C
   starts it (09bfd6), 0x2D stops it, 0x16 is the bus status from the driver: 3 in state 0x20 =
   bus-off -> 09c2ce, 0 in state 0x30 = fine again -> 0x20 (09c04a). Anything unexpected only counts
   0xCC52. CORRECTS 41_cam_io_leftovers.tsv, which had 0x20 as starting and 0x30 as online */

void can2_nm_sm(ushort param_1)

{
  char cVar1;
  
  if (v_can2_nm_state == 0) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0x70000) == ',') {
      DAT_00fb6c = 0x1d;
      can2_il_request(0xfb6c);
      can2_mode_broadcast(0x6f);
      DAT_00ceff = 0;
      DAT_00cc55 = 0;
      DAT_00cf00 = 0;
      can2_rx_timeout_init();
      DAT_00fd92 = DAT_00fd92 & 0xfbff;
      v_can2_nm_state = 0x20;
      return;
    }
  }
  else if (v_can2_nm_state == 0x20) {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x70000);
    if (cVar1 == '\x16') {
      cVar1 = *(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
      if (cVar1 == '\x03') {
        can2_nm_bus_off();
        return;
      }
      if (cVar1 == 'P') {
        return;
      }
    }
    else if (cVar1 == '-') {
LAB_09c05e:
      can2_nm_go_offline();
      return;
    }
  }
  else if (v_can2_nm_state == 0x30) {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x70000);
    if (cVar1 == '\x16') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) == '\0') {
        can2_mode_broadcast(0x6f);
        v_can2_nm_state = 0x20;
        return;
      }
    }
    else if (cVar1 == '-') {
      DAT_00fd92 = DAT_00fd92 & 0xfbff;
      goto LAB_09c05e;
    }
  }
  DAT_00cc52 = DAT_00cc52 + '\x01';
  return;
}


/* ---- disassembly ----
09bfb6  mov r13,0xfb74
09bfba  jmpr cc_EQ,0x09bfcc
09bfbc  cmp r13,#0x20
09bfc0  jmpr cc_EQ,0x09c00e
09bfc2  cmp r13,#0x30
09bfc6  jmpr cc_EQ,0x09c034
09bfc8  jmpa cc_UC,0x09c064
09bfcc  LAB_09bfcc: movb RL1,[r12]
09bfce  cmpb RL1,#0x2c
09bfd2  jmpa cc_NE,0x09c064
09bfd6  movb RL1,#0x1d
09bfda  movb 0xfb6c,RL1
09bfde  mov r12,#0xfb6c
09bfe2  calls 0x09b774
09bfe6  mov r12,#0x6f
09bfea  calls 0x09c288
09bfee  movb 0xcc55,0xff1c
09bff2  movb 0xceff,0xff1c
09bff6  movb RL1,#0x0
09bff8  LAB_09bff8: movb RL2,#0x0
09bffa  movbz r12,RL1
09bffc  movb [r12+#0xcf00],RL2
09c000  addb RL1,#0x1
09c002  cmpb RL1,#0x1
09c004  jmpr cc_C,0x09bff8
09c006  calls 0x09c2b8
09c00a  bclr 0xfd92.0xa
09c00c  jmpr cc_UC,0x09c052
09c00e  LAB_09c00e: movb RL1,[r12]
09c010  cmpb RL1,#0x16
09c014  jmpr cc_EQ,0x09c01e
09c016  cmpb RL1,#0x2d
09c01a  jmpr cc_EQ,0x09c05e
09c01c  jmpr cc_UC,0x09c064
09c01e  LAB_09c01e: movb RL1,[r12+#0x2]
09c022  cmpb RL1,#0x3
09c024  jmpr cc_EQ,0x09c02e
09c026  cmpb RL1,#0x50
09c02a  jmpr cc_EQ,0x09c068
09c02c  jmpr cc_UC,0x09c064
09c02e  LAB_09c02e: calls 0x09c2ce
09c032  rets
09c034  LAB_09c034: movb RL1,[r12]
09c036  cmpb RL1,#0x16
09c03a  jmpr cc_EQ,0x09c044
09c03c  cmpb RL1,#0x2d
09c040  jmpr cc_EQ,0x09c05c
09c042  jmpr cc_UC,0x09c064
09c044  LAB_09c044: movb RL1,[r12+#0x2]
09c048  jmpr cc_NE,0x09c064
09c04a  mov r12,#0x6f
09c04e  calls 0x09c288
09c052  LAB_09c052: mov r12,#0x20
09c056  mov 0xfb74,r12
09c05a  rets
09c05c  LAB_09c05c: bclr 0xfd92.0xa
09c05e  LAB_09c05e: calls 0x09c2fa
09c062  rets
09c064  LAB_09c064: subb 0xcc52,0xff1e
09c068  LAB_09c068: rets
*/
