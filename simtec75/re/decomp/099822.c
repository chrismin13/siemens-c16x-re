// can_drv_ctrl_sm @ 099822  (512 bytes)

/* WARNING: Removing unreachable block (ram,0x0998b2) */
/* WARNING: Removing unreachable block (ram,0x099940) */
/* WARNING: Removing unreachable block (ram,0x09997c) */
/* CAN1 supervision, state 0xF7E2: 0 off, 0x20 on without receive time limits, 0x30 on with time
   limits. Codes: 0x0A start, 0x0B stop, 0x0C take over which messages are supervised (0xCD52), 0x0D
   value 0 = time limits on, other = off, 0x22 bus status (calls can_busoff_indication; bus-off also
   sets the controller up again), 0x2F message overdue (can_rx_timeout_set), 0x30 message back
   (can_rx_timeout_clear), the last two only for supervised messages. Wrong codes count 0xCD51
   (099822) */

undefined1 can_drv_ctrl_sm(ushort param_1)

{
  char cVar1;
  ushort uVar2;
  
  if (DAT_00f7e2 == 0) {
    if (*(char *)((uint3)(param_1 & 0x3fff) + 0x70000) == '\n') {
      DAT_00f7e2 = 0x20;
      DAT_00f7e8 = 0xcd53;
      DAT_070d52 = 0;
      return 0;
    }
    goto LAB_099a1a;
  }
  if (DAT_00f7e2 == 0x20) {
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x70000);
    if (cVar1 == '\v') {
      DAT_00f7e2 = 0;
      return 0;
    }
    if (cVar1 == '\r') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) == '\0') {
        DAT_00f7e2 = 0x30;
        return 0;
      }
      goto LAB_099a1a;
    }
    if (cVar1 == '\f') {
      DAT_00f7e8 = 0xcd53;
      DAT_00f7ea = param_1 + 3;
      DAT_070d52 = *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
      return 0;
    }
    if (cVar1 != '\"') {
      if (cVar1 == '0') {
        uVar2 = (ushort)*(byte *)((uint3)(*(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) >> 3) +
                                 0xcd52) &
                1 << (*(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) & 7);
        if (uVar2 != 0) {
          sys_stub_0b26fc(uVar2);
          return 0;
        }
        return 0;
      }
      goto LAB_099a1a;
    }
  }
  else {
    if (DAT_00f7e2 != 0x30) goto LAB_099a1a;
    cVar1 = *(char *)((uint3)(param_1 & 0x3fff) + 0x70000);
    if (cVar1 == '\v') {
      DAT_00f7e2 = 0;
      return 0;
    }
    if (cVar1 == '\r') {
      if (*(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000) == '\0') {
        DAT_00f7e2 = 0x20;
        return 0;
      }
      goto LAB_099a1a;
    }
    if (cVar1 == '\f') {
      DAT_00f7e8 = 0xcd53;
      DAT_00f7ea = param_1 + 3;
      DAT_070d52 = *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
      return 0;
    }
    if (cVar1 != '\"') {
      if (cVar1 == '0') {
        uVar2 = (ushort)*(byte *)((uint3)(*(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) >> 3) +
                                 0xcd52) &
                1 << (*(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) & 7);
        if (uVar2 != 0) {
          can_rx_timeout_clear(*(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000),uVar2);
          return 0;
        }
        return 0;
      }
      if (cVar1 == '/') {
        uVar2 = (ushort)*(byte *)((uint3)(*(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) >> 3) +
                                 0xcd52) &
                1 << (*(byte *)((uint3)(param_1 + 3 & 0x3fff) + 0x70000) & 7);
        if (uVar2 != 0) {
          can_rx_timeout_set(*(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000),uVar2);
          return 0;
        }
        return 0;
      }
      goto LAB_099a1a;
    }
  }
  cVar1 = *(char *)((uint3)(param_1 + 2 & 0x3fff) + 0x70000);
  if (cVar1 == '\x03') {
    can_busoff_indication(3);
    DAT_00f7e4 = 0x33;
    can_drv_process(0xf7e4);
    return 0;
  }
  if (cVar1 == '\0') {
    can_busoff_indication(0);
    return 0;
  }
  if (cVar1 == '\x02') {
    can_busoff_indication(2);
    return 0;
  }
  if (cVar1 == '\x01') {
    can_busoff_indication(1);
    return 0;
  }
LAB_099a1a:
  DAT_00cd51 = DAT_00cd51 + '\x01';
  return 0;
}


/* ---- disassembly ----
099822  mov r13,0xf7e2
099826  jmpr cc_EQ,0x09983a
099828  cmp r13,#0x20
09982c  jmpr cc_EQ,0x099848
09982e  cmp r13,#0x30
099832  jmpa cc_EQ,0x0998de
099836  jmpa cc_UC,0x099a1a
09983a  LAB_09983a: movb RL1,[r12]
09983c  cmpb RL1,#0xa
099840  jmpa cc_EQ,0x099920
099844  jmpa cc_UC,0x099a1a
099848  LAB_099848: movb RL1,[r12]
09984a  cmpb RL1,#0xb
09984e  jmpa cc_EQ,0x09990e
099852  cmpb RL1,#0xd
099856  jmpr cc_EQ,0x099870
099858  cmpb RL1,#0xc
09985c  jmpr cc_EQ,0x099884
09985e  cmpb RL1,#0x22
099862  jmpa cc_EQ,0x099982
099866  cmpb RL1,#0x30
09986a  jmpr cc_EQ,0x0998b8
09986c  jmpa cc_UC,0x099a1a
099870  LAB_099870: movb RL1,[r12+#0x2]
099874  jmpa cc_NE,0x099a1a
099878  mov r12,#0x30
09987c  mov 0xf7e2,r12
099880  jmpa cc_UC,0x099a1e
099884  LAB_099884: mov r13,#0xcd52
099888  mov 0xf7e8,r13
09988c  add r12,#0x2
09988e  mov 0xf7ea,r12
099892  mov r12,#0x0
099894  LAB_099894: mov r13,0xf7ea
099898  movb RL1,[r13+]
09989a  mov 0xf7ea,r13
09989e  mov r14,0xf7e8
0998a2  mov r15,0xf7e8
0998a6  add r15,#0x1
0998a8  mov 0xf7e8,r15
0998ac  movb [r14],RL1
0998ae  add r12,#0x1
0998b0  cmp r12,#0x1
0998b2  jmpr cc_C,0x099894
0998b4  jmpa cc_UC,0x099a1e
0998b8  LAB_0998b8: mov r13,r12
0998ba  add r13,#0x3
0998bc  movb RL1,[r13]
0998be  movbz r1,RL1
0998c0  shr r1,#0x3
0998c2  movb RL2,[r1+#0xcd52]
0998c6  movbz r12,RL2
0998c8  movb RL1,[r13]
0998ca  and r1,#0x7
0998cc  mov r13,#0x1
0998ce  shl r13,r1
0998d0  and r12,r13
0998d2  jmpa cc_EQ,0x099a1e
0998d6  calls 0x0b26fc
0998da  jmpa cc_UC,0x099a1e
0998de  LAB_0998de: movb RL1,[r12]
0998e0  cmpb RL1,#0xb
0998e4  jmpr cc_EQ,0x09990e
0998e6  cmpb RL1,#0xd
0998ea  jmpr cc_EQ,0x099916
0998ec  cmpb RL1,#0xc
0998f0  jmpr cc_EQ,0x09994e
0998f2  cmpb RL1,#0x22
0998f6  jmpa cc_EQ,0x099982
0998fa  cmpb RL1,#0x30
0998fe  jmpa cc_EQ,0x0999ca
099902  cmpb RL1,#0x2f
099906  jmpa cc_EQ,0x0999f2
09990a  jmpa cc_UC,0x099a1a
09990e  LAB_09990e: mov 0xf7e2,0xff1c
099912  jmpa cc_UC,0x099a1e
099916  LAB_099916: movb RL1,[r12+#0x2]
09991a  jmpr cc_EQ,0x099942
09991c  jmpa cc_UC,0x099a1a
099920  LAB_099920: mov r12,#0xcd52
099924  mov 0xf7e8,r12
099928  mov r12,#0x0
09992a  LAB_09992a: movb RL1,#0x0
09992c  mov r13,0xf7e8
099930  mov r14,0xf7e8
099934  add r14,#0x1
099936  mov 0xf7e8,r14
09993a  movb [r13],RL1
09993c  add r12,#0x1
09993e  cmp r12,#0x1
099940  jmpr cc_C,0x09992a
099942  LAB_099942: mov r12,#0x20
099946  mov 0xf7e2,r12
09994a  jmpa cc_UC,0x099a1e
09994e  LAB_09994e: mov r13,#0xcd52
099952  mov 0xf7e8,r13
099956  add r12,#0x2
099958  mov 0xf7ea,r12
09995c  mov r12,#0x0
09995e  LAB_09995e: mov r13,0xf7ea
099962  movb RL1,[r13+]
099964  mov 0xf7ea,r13
099968  mov r14,0xf7e8
09996c  mov r15,0xf7e8
099970  add r15,#0x1
099972  mov 0xf7e8,r15
099976  movb [r14],RL1
099978  add r12,#0x1
09997a  cmp r12,#0x1
09997c  jmpr cc_C,0x09995e
09997e  jmpa cc_UC,0x099a1e
099982  LAB_099982: movb RL1,[r12+#0x2]
099986  cmpb RL1,#0x3
099988  jmpr cc_EQ,0x09999a
09998a  cmpb RL1,#0x0
09998c  jmpr cc_EQ,0x0999b2
09998e  cmpb RL1,#0x2
099990  jmpr cc_EQ,0x0999ba
099992  cmpb RL1,#0x1
099994  jmpr cc_EQ,0x0999c2
099996  jmpa cc_UC,0x099a1a
09999a  LAB_09999a: mov r12,#0x3
09999c  calls 0x0b26e0
0999a0  movb RL1,#0x33
0999a4  movb 0xf7e4,RL1
0999a8  mov r12,#0xf7e4
0999ac  calls 0x098d26
0999b0  jmpr cc_UC,0x099a1e
0999b2  LAB_0999b2: mov r12,#0x0
0999b4  calls 0x0b26e0
0999b8  jmpr cc_UC,0x099a1e
0999ba  LAB_0999ba: mov r12,#0x2
0999bc  calls 0x0b26e0
0999c0  jmpr cc_UC,0x099a1e
0999c2  LAB_0999c2: mov r12,#0x1
0999c4  calls 0x0b26e0
0999c8  jmpr cc_UC,0x099a1e
0999ca  LAB_0999ca: mov r13,r12
0999cc  add r13,#0x3
0999ce  movb RL1,[r13]
0999d0  movbz r1,RL1
0999d2  shr r1,#0x3
0999d4  movb RL2,[r1+#0xcd52]
0999d8  movbz r14,RL2
0999da  movb RL1,[r13]
0999dc  and r1,#0x7
0999de  mov r13,#0x1
0999e0  shl r13,r1
0999e2  and r14,r13
0999e4  jmpr cc_EQ,0x099a1e
0999e6  movb RL1,[r12+#0x2]
0999ea  movbz r12,RL1
0999ec  calls 0x0b26cc
0999f0  jmpr cc_UC,0x099a1e
0999f2  LAB_0999f2: mov r13,r12
0999f4  add r13,#0x3
0999f6  movb RL1,[r13]
0999f8  movbz r1,RL1
0999fa  shr r1,#0x3
0999fc  movb RL2,[r1+#0xcd52]
099a00  movbz r14,RL2
099a02  movb RL1,[r13]
099a04  and r1,#0x7
099a06  mov r13,#0x1
099a08  shl r13,r1
099a0a  and r14,r13
099a0c  jmpr cc_EQ,0x099a1e
099a0e  movb RL1,[r12+#0x2]
099a12  movbz r12,RL1
099a14  calls 0x0b26b4
099a18  jmpr cc_UC,0x099a1e
099a1a  LAB_099a1a: subb 0xcd51,0xff1e
099a1e  LAB_099a1e: movb RL4,#0x0
099a20  rets
*/
