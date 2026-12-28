// can_isr @ 09de58  (240 bytes)

/* Interrupt of CAN1 (0xEF00, the HS-CAN of the car). Reads the interrupt number until none is left:
   1 = bus status (bus-off -> 0xF7EE.2, over -> .3, error warning -> .4), 2 = object 15, a frame
   that is copied at once to 0xCD56, others = object n: sent -> list 0xF7F0 and 0xF7EE.0 (object 13
   also counts 0xCD53), received -> list 0xF7F2 and .1. Then raises event 13, the real work is done
   in can_event_task (09de58) */

void can_isr(void)

{
  bool bVar1;
  undefined1 *puVar2;
  ushort uVar3;
  char cVar4;
  byte bVar5;
  ushort uVar6;
  short sVar7;
  ushort unaff_r8;
  ushort uVar8;
  
  uVar8 = unaff_r8 & 0xfffd;
  bVar1 = false;
  while (uVar6 = DAT_072f02 & 0xff, uVar6 != 0) {
    DAT_00f7ec = 0;
    if (uVar6 == 1) {
      if ((bool)((byte)uVar8 & 1 ^ (byte)PSW & 1)) {
        uVar6 = uVar8 & 1;
        uVar8 = DAT_072f00 >> 0xf;
        if (uVar6 == 1) {
          DAT_00f7ee = DAT_00f7ee | 4;
        }
        else {
          DAT_00f7ee = DAT_00f7ee | 8;
        }
      }
      if ((short)(DAT_072f00 << 1) < 0) {
        DAT_00f7ee = DAT_00f7ee | 0x10;
      }
    }
    else {
      if (uVar6 == 2) {
        sVar7 = 0xe;
        uVar6 = 0xeff0;
        if (((ushort)PTR_DAT_072ff0 | 0xfcff) == 0xfeff) {
          uVar3 = 0xcd56;
          cVar4 = '\b';
          puVar2 = (undefined1 *)0xeff7;
          do {
            *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) = *puVar2;
            uVar3 = uVar3 + 1;
            cVar4 = cVar4 + -1;
            puVar2 = puVar2 + 1;
          } while (cVar4 != '\0');
          DAT_00f808 = ((ushort)PTR_DAT_072ff6 & 0xf0) >> 4;
          PTR_DAT_072ff0._0_2_ = 0x7dff;
        }
      }
      else {
        sVar7 = uVar6 - 3;
        uVar6 = sVar7 * 0x10 + 0xef10;
        *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0x70000) = 0xfffd;
      }
      if ((*(byte *)((uint3)(uVar6 + 6 & 0x3fff) + 0x70000) & 8) == 0) {
        bVar5 = 2;
        DAT_00f7f2 = DAT_00f7f2 | 0x8000U >> sVar7;
      }
      else {
        bVar5 = 1;
        DAT_00f7f0 = DAT_00f7f0 | 0x8000U >> sVar7;
        if (sVar7 == 0xc) {
          DAT_00cd53 = DAT_00cd53 + '\x01';
        }
      }
      DAT_00f7ee = DAT_00f7ee | bVar5;
    }
    bVar1 = true;
  }
  if (bVar1) {
    v_sched_evt_overrun =
         v_sched_evt_overrun & 0xdfff | v_sched_evt_overrun & 0x2000 | v_sched_evt_pend & 0x2000;
    v_sched_evt_pend = v_sched_evt_pend & 0xdfff | v_sched_evt_enable & 0x2000;
  }
  return;
}


/* ---- disassembly ----
09de58  scxt 0xfe10,#0xf2e0
09de5c  nop
09de5e  bclr r8.0x1
09de60  mov r3,#0xef00
09de64  mov r4,#0xef02
09de68  LAB_09de68: mov r0,[r4]
09de6a  and r0,#0xff
09de6e  jmpr cc_EQ,0x09df38
09de70  bset r8.0x1
09de72  movb RL2,#0x0
09de74  movb 0xf7ec,RL2
09de78  cmp r0,#0x1
09de7a  jmpr cc_NE,0x09dea8
09de7c  mov r0,[r3]
09de7e  bcmp r8.0x0,0xff10.0x0
09de82  jmpr cc_NN,0x09de98
09de84  bmov r8.0x0,r0.0xf
09de88  jmpr cc_NN,0x09de92
09de8a  movb RL2,#0x4
09de8c  orb 0xf7ee,RL2
09de90  jmpr cc_UC,0x09de98
09de92  LAB_09de92: movb RL2,#0x8
09de94  orb 0xf7ee,RL2
09de98  LAB_09de98: shl r0,#0x1
09de9a  jmpr cc_NN,0x09dea6
09de9c  movb RL2,#0x10
09dea0  orb 0xf7ee,RL2
09dea4  jmpr cc_UC,0x09dea6
09dea6  LAB_09dea6: jmpr cc_UC,0x09df36
09dea8  LAB_09dea8: cmp r0,#0x2
09deaa  jmpr cc_NE,0x09def2
09deac  mov r6,#0xe
09deae  mov r0,r6
09deb0  shl r0,#0x4
09deb2  mov r5,#0xef10
09deb6  add r5,r0
09deb8  mov r0,[r5]
09deba  or r0,#0xfcff
09debe  cmp r0,#0xfeff
09dec2  jmpr cc_NE,0x09def0
09dec4  mov r0,r5
09dec6  add r0,#0x7
09dec8  mov r1,#0xcd56
09decc  movb RL2,#0x8
09dece  LAB_09dece: movb [r1],[r0+]
09ded0  add r1,#0x1
09ded2  subb RL2,#0x1
09ded4  jmpr cc_NE,0x09dece
09ded6  mov r0,[r5+#0x6]
09deda  and r0,#0xf0
09dede  shr r0,#0x4
09dee0  mov 0xf808,r0
09dee4  mov r0,#0xfffd
09dee8  mov [r5],r0
09deea  mov r0,#0x7dff
09deee  mov [r5],r0
09def0  LAB_09def0: jmpr cc_UC,0x09df06
09def2  LAB_09def2: mov r6,r0
09def4  sub r6,#0x3
09def6  mov r0,r6
09def8  shl r0,#0x4
09defa  mov r5,#0xef10
09defe  add r5,r0
09df00  mov r0,#0xfffd
09df04  mov [r5],r0
09df06  LAB_09df06: mov r7,#0x8000
09df0a  shr r7,r6
09df0c  movb RL2,[r5+#0x6]
09df10  andb RL2,#0x8
09df14  jmpr cc_EQ,0x09df2c
09df16  movb RL2,#0x1
09df18  or 0xf7f0,r7
09df1c  cmp r6,#0xc
09df20  jmpr cc_NE,0x09df2a
09df22  movb RH2,#0x1
09df24  addb 0xcd53,RH2
09df28  jmpr cc_UC,0x09df2a
09df2a  LAB_09df2a: jmpr cc_UC,0x09df32
09df2c  LAB_09df2c: movb RL2,#0x2
09df2e  or 0xf7f2,r7
09df32  LAB_09df32: orb 0xf7ee,RL2
09df36  LAB_09df36: jmpr cc_UC,0x09de68
09df38  LAB_09df38: jnb r8.0x1,0x09df44
09df3c  bor 0xfdf8.0xd,0xfdf4.0xd
09df40  bmov 0xfdf4.0xd,0xfdf6.0xd
09df44  LAB_09df44: pop 0xfe10
09df46  reti
*/
