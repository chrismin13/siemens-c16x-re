// diag_a9_task @ 0d90fc  (1562 bytes)

/* task 0x74 (10 ms): $A9 DTC readout state machine scanning 0x90E90 (up to 0x76 ids, 15/call) and
   pushing 0x80/0x81/0x8F frames to DPID ring 0xD0D3 */

void diag_a9_task(void)

{
  ushort uVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  undefined1 uVar5;
  ushort uVar6;
  
  if ((DAT_00fd46 & 0x400) == 0) {
    if ((v_eng_flags3 & 0x400) != 0) {
      diag_a9_reset();
    }
  }
  else if ((v_eng_flags3 & 0x400) == 0) {
    v_eng_flags3 = v_eng_flags3 | 0x400;
    DAT_00cbfa = -0x7f;
    DAT_00cbff = 0x12;
    v_dpid_flags = v_dpid_flags + 1 | 0x10;
    DAT_00cbfb = 0;
  }
  if (DAT_00d0d0 == '\x04') {
    DAT_00d0d1 = 4;
  }
  if (DAT_00cbfa == -0x80) {
    if ((v_eng_flags3 & 0x200) == 0) {
      uVar6 = (ushort)DAT_00cbfb;
      DAT_00cbfb = DAT_00cbfb + 0xf;
      if (0x75 < DAT_00cbfb) {
        DAT_00cbfb = 0x76;
      }
      DAT_00cbff = 0;
      if (uVar6 < DAT_00cbfb) {
        do {
          uVar1 = uVar6 * 8 + 0x8e90;
          if ((*(char *)((uint3)(*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0x3fff) + 0x70000)
               == DAT_00cbfc) &&
             ((ushort)*(byte *)((uint3)(*(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) + 1U & 0x3fff)
                               + 0x70000) +
              (ushort)*(byte *)((uint3)(uVar6 * 8 + 0x8e96 & 0x3fff) + 0x70000) ==
              (ushort)DAT_00cbfd)) {
            bVar4 = 0;
            goto LAB_0d91ca;
          }
          uVar6 = uVar6 + 1;
        } while (uVar6 < DAT_00cbfb);
      }
      goto LAB_0d92d8;
    }
  }
  else {
    if (DAT_00cbfa != -0x7f) {
      if (DAT_00cbfa != -0x71) {
        return;
      }
      if ((v_dpid_flags & 0xe0) == 0) {
        if ((DAT_00fd46 & 0x2000) == 0) {
          return;
        }
        v_dpid_flags = v_dpid_flags + 1 | 0x10;
        DAT_00cbfa = '\0';
        v_eng_flags3 = v_eng_flags3 & 0xfeff;
        DAT_00fd46 = DAT_00fd46 & 0xcfff;
        if (DAT_00d0d1 == 4) {
          DAT_00d0d1 = 0;
        }
        (&v_dpid_ring)[(uint3)DAT_00d0d1 * 8] = 0x8f;
        (&DAT_00d0d4)[(uint3)DAT_00d0d1 * 8] = (&DAT_00d206)[(uint3)DAT_00c894 * 0x20];
        (&DAT_00d0d5)[(uint3)DAT_00d0d1 * 8] = (&DAT_00d205)[(uint3)DAT_00c894 * 0x20];
        (&DAT_00d0d6)[(uint3)DAT_00d0d1 * 8] =
             *(undefined1 *)((int3)&DAT_00d1fc + (uint3)DAT_00c894 * 0x20 + 1);
        *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d7) = 0;
        *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d8) = 0;
        *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d9) = 0;
        *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0da) = 0;
        DAT_00d0d1 = DAT_00d0d1 + 1;
        if (DAT_00d0d1 == 4) {
          DAT_00d0d1 = 0;
        }
        goto LAB_0d96f0;
      }
      DAT_00cbfa = '\0';
      DAT_00fd46 = DAT_00fd46 & 0xefff;
      goto LAB_0d970a;
    }
    if ((v_eng_flags3 & 0x200) == 0) {
      if (DAT_00cc00 != '\0') {
        DAT_00cc00 = DAT_00cc00 + -1;
        return;
      }
      if (((v_eng_flags3 & 0x400) == 0) && ((DAT_00fd02 & 0x10) == 0)) {
        bVar4 = (byte)(4 / (v_dpid_flags & 0xf));
      }
      else {
        if ((v_eng_flags3 & 0x400) == 0) {
          DAT_00cc00 = 'd';
        }
        else {
          DAT_00cc00 = -0x38;
        }
        bVar4 = 1;
      }
      bVar2 = 0;
      bVar3 = 0;
      uVar6 = (ushort)DAT_00cbfb;
      if ((DAT_00cbff & 0x25) == 0) {
        if ((((v_eng_flags3 & 0x400) != 0) || ((DAT_00fd02 & 0x10) != 0)) ||
           (DAT_00cbfb = DAT_00cbfb + 3, 9 < DAT_00cbfb)) {
          DAT_00cbfb = 10;
        }
        bVar2 = bVar3;
        if (uVar6 < DAT_00cbfb) {
          do {
            uVar1 = uVar6 * 0x20;
            if ((DAT_00cbff & *(byte *)((uint3)(uVar1 + 0xd1fe & 0x3fff) + 0x70000)) != 0) {
              if (DAT_00d0d1 == 4) {
                DAT_00d0d1 = 0;
              }
              (&v_dpid_ring)[(uint3)DAT_00d0d1 * 8] = 0x81;
              (&DAT_00d0d4)[(uint3)DAT_00d0d1 * 8] = (&DAT_00d206)[uVar1];
              (&DAT_00d0d5)[(uint3)DAT_00d0d1 * 8] = (&DAT_00d205)[uVar1];
              (&DAT_00d0d6)[(uint3)DAT_00d0d1 * 8] =
                   *(undefined1 *)((int3)&DAT_00d1fc + (uint3)uVar1 + 1);
              *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d7) =
                   *(undefined1 *)((uint3)(uVar1 + 0xd1fe & 0x3fff) + 0x70000);
              *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d8) = 0;
              *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d9) = 0;
              *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0da) = 0;
              DAT_00d0d1 = DAT_00d0d1 + 1;
              bVar3 = bVar3 + 1;
              bVar2 = (char)uVar6 + 1;
              if ((bVar4 <= bVar3) && (DAT_00cbfb = bVar2, DAT_00d0d1 == 4)) {
                DAT_00d0d1 = 0;
              }
            }
            uVar6 = uVar6 + 1;
            bVar2 = bVar3;
          } while (uVar6 < DAT_00cbfb);
        }
      }
      else {
        DAT_00cbfb = DAT_00cbfb + 0xf;
        if (0x76 < DAT_00cbfb) {
          DAT_00cbfb = 0x77;
        }
        if (uVar6 < DAT_00cbfb) {
          do {
            if ((DAT_00cbff & *(byte *)((uint3)(uVar6 + 0xc81d & 0x3fff) + 0x70000)) != 0) {
              uVar1 = uVar6 * 8 + 0x8e90;
              if (DAT_00d0d1 == 4) {
                DAT_00d0d1 = 0;
              }
              (&v_dpid_ring)[(uint3)DAT_00d0d1 * 8] = 0x81;
              (&DAT_00d0d4)[(uint3)DAT_00d0d1 * 8] =
                   *(undefined1 *)
                    ((uint3)(*(ushort *)((uint3)(uVar1 & 0x3fff) + 0x70000) & 0x3fff) + 0x70000);
              (&DAT_00d0d5)[(uint3)DAT_00d0d1 * 8] =
                   *(char *)((uint3)(*(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) + 1U & 0x3fff) +
                            0x70000) + *(char *)((uint3)(uVar6 * 8 + 0x8e96 & 0x3fff) + 0x70000);
              if (((&DAT_00d0d4)[(uint3)DAT_00d0d1 * 8] != '\0') ||
                 ((&DAT_00d0d5)[(uint3)DAT_00d0d1 * 8] != '\0')) {
                uVar5 = obd_fault_get_symptom(uVar6);
                (&DAT_00d0d6)[(uint3)DAT_00d0d1 * 8] = uVar5;
                if ((&DAT_00d0d6)[(uint3)DAT_00d0d1 * 8] == '\0') {
                  *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d7) =
                       *(undefined1 *)((uint3)(uVar6 + 0xc81d & 0x3fff) + 0x70000);
                }
                else {
                  uVar5 = obd_fault_get_status(uVar6);
                  *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d7) = uVar5;
                }
                *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d8) = 0;
                *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d9) = 0;
                *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0da) = 0;
                DAT_00d0d1 = DAT_00d0d1 + 1;
                bVar2 = bVar2 + 1;
                bVar3 = (char)uVar6 + 1;
                if ((bVar4 <= bVar2) && (DAT_00cbfb = bVar3, DAT_00d0d1 == 4)) {
                  DAT_00d0d1 = 0;
                }
              }
            }
            uVar6 = uVar6 + 1;
          } while (uVar6 < DAT_00cbfb);
        }
      }
      DAT_00cbfb = (byte)uVar6;
      if (((uVar6 < 10) || ((DAT_00cbff & 0x25) != 0)) && (uVar6 < 0x77)) {
        return;
      }
      if (bVar4 <= bVar2) {
        return;
      }
      if (DAT_00d0d1 == 4) {
        DAT_00d0d1 = 0;
      }
      DAT_00cbfa = 0;
      DAT_00fd46 = DAT_00fd46 & 0xefff;
      if ((v_dpid_flags & 0xf) != 0) {
        v_dpid_flags = v_dpid_flags - 1;
      }
      v_dpid_flags = v_dpid_flags & 0xef;
      (&v_dpid_ring)[(uint3)DAT_00d0d1 * 8] = 0x81;
      (&DAT_00d0d4)[(uint3)DAT_00d0d1 * 8] = 0;
      (&DAT_00d0d5)[(uint3)DAT_00d0d1 * 8] = 0;
      (&DAT_00d0d6)[(uint3)DAT_00d0d1 * 8] = 0;
      *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d7) = 0xff;
      *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d8) = 0;
      *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d9) = 0;
      *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0da) = 0;
      if ((byte)(DAT_00d0d1 + 1) != '\x04') {
        DAT_00d0d1 = DAT_00d0d1 + 1;
        return;
      }
      DAT_00d0d1 = 0;
      return;
    }
  }
  v_eng_flags3 = v_eng_flags3 & 0xfdff;
LAB_0d970a:
  diag_a9_push_end();
  return;
  while (bVar4 = bVar4 + 1, bVar4 < 8) {
LAB_0d91ca:
    if (*(char *)((uint3)(*(short *)((uint3)(uVar1 & 0x3fff) + 0x70000) + 8 + (ushort)bVar4 & 0x3fff
                         ) + 0x70000) == DAT_00cbfe) {
      bVar4 = obd_fault_find_slot(uVar6);
      if (bVar4 == 0xff) {
        DAT_00cbff = (&v_flt_id_flags)[uVar6];
      }
      else {
        DAT_00cbff = (&DAT_00d1fe)[(uint3)bVar4 * 0x20];
      }
      DAT_00cbfa = '\0';
      DAT_00fd46 = DAT_00fd46 & 0xefff;
      if (DAT_00d0d1 == 4) {
        DAT_00d0d1 = 0;
      }
      (&v_dpid_ring)[(uint3)DAT_00d0d1 * 8] = 0x80;
      (&DAT_00d0d4)[(uint3)DAT_00d0d1 * 8] = DAT_00cbfc;
      (&DAT_00d0d5)[(uint3)DAT_00d0d1 * 8] = DAT_00cbfd;
      (&DAT_00d0d6)[(uint3)DAT_00d0d1 * 8] = DAT_00cbfe;
      *(byte *)((uint3)DAT_00d0d1 * 8 + 0xd0d7) = DAT_00cbff;
      *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d8) = 0;
      *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0d9) = 0;
      *(undefined1 *)((uint3)DAT_00d0d1 * 8 + 0xd0da) = 0;
      DAT_00d0d1 = DAT_00d0d1 + 1;
      if (DAT_00d0d1 == 4) {
        DAT_00d0d1 = 0;
      }
      break;
    }
  }
  if ((DAT_00d0ca == '\0') && (DAT_00cbfa != '\0')) {
    DAT_00d0cb = 0x7f;
    DAT_00d0cc = 0xa9;
    DAT_00d0cd = 0x31;
    DAT_00d0ca = '\x03';
  }
  DAT_00cbfa = '\0';
  uVar6 = uVar6 + 1;
  DAT_00cbfb = (byte)uVar6;
LAB_0d92d8:
  if (0x75 < uVar6) {
    if ((DAT_00d0ca == '\0') && (DAT_00cbfa != '\0')) {
      DAT_00d0cb = 0x7f;
      DAT_00d0cc = 0xa9;
      DAT_00d0cd = 0x31;
      DAT_00d0ca = '\x03';
    }
    DAT_00cbfa = '\0';
  }
  if (DAT_00cbfa != '\0') {
    return;
  }
LAB_0d96f0:
  if ((v_dpid_flags & 0xf) != 0) {
    v_dpid_flags = v_dpid_flags - 1;
  }
  v_dpid_flags = v_dpid_flags & 0xef;
  return;
}


/* ---- disassembly ----
0d90fc  mov [-r0],r8
0d90fe  mov [-r0],r7
0d9100  mov [-r0],r6
0d9102  jnb 0xfd46.0xa,0x0d912e
0d9106  jb 0xfd7e.0xa,0x0d9136
0d910a  bset 0xfd7e.0xa
0d910c  movb RL1,#0x81
0d9110  movb 0xcbfa,RL1
0d9114  movb RL2,#0x12
0d9118  movb 0xcbff,RL2
0d911c  subb 0xd0d2,0xff1e
0d9120  movb RL3,#0x10
0d9124  orb 0xd0d2,RL3
0d9128  movb 0xcbfb,0xff1c
0d912c  jmpr cc_UC,0x0d9136
0d912e  LAB_0d912e: jnb 0xfd7e.0xa,0x0d9136
0d9132  calls 0x0d90ea
0d9136  LAB_0d9136: movb RL6,0xd0d0
0d913a  cmpb RL6,#0x4
0d913c  jmpr cc_NE,0x0d9144
0d913e  movb RL7,#0x4
0d9140  movb 0xd0d1,RL7
0d9144  LAB_0d9144: movb RL6,0xcbfa
0d9148  cmpb RL6,#0x80
0d914c  jmpr cc_EQ,0x0d9162
0d914e  cmpb RL6,#0x81
0d9152  jmpa cc_EQ,0x0d9318
0d9156  cmpb RL6,#0x8f
0d915a  jmpa cc_EQ,0x0d9632
0d915e  jmpa cc_UC,0x0d970e
0d9162  LAB_0d9162: jnb 0xfd7e.0x9,0x0d916a
0d9166  jmpa cc_UC,0x0d9708
0d916a  LAB_0d916a: movbz r8,0xcbfb
0d916e  movbz r6,0xcbfb
0d9172  add r6,#0xf
0d9176  movb 0xcbfb,RL6
0d917a  movbz r7,RL6
0d917c  cmp r7,#0x76
0d9180  jmpr cc_SLT,0x0d918a
0d9182  movb RL7,#0x76
0d9186  movb 0xcbfb,RL7
0d918a  LAB_0d918a: movb 0xcbff,0xff1c
0d918e  movbz r6,0xcbfb
0d9192  cmp r6,r8
0d9194  jmpa cc_ULE,0x0d92d8
0d9198  LAB_0d9198: mov r12,#0x8e90
0d919c  mov r6,r8
0d919e  shl r6,#0x3
0d91a0  add r12,r6
0d91a2  mov r6,[r12]
0d91a4  movb RL6,[r6]
0d91a6  cmpb RL6,0xcbfc
0d91aa  jmpa cc_NE,0x0d92cc
0d91ae  mov r6,[r12]
0d91b0  movb RL7,[r6+#0x1]
0d91b4  movbz r6,RL7
0d91b6  movb RL7,[r12+#0x6]
0d91ba  movbz r7,RL7
0d91bc  add r6,r7
0d91be  movbz r7,0xcbfd
0d91c2  cmp r6,r7
0d91c4  jmpa cc_NE,0x0d92cc
0d91c8  movb RL6,#0x0
0d91ca  LAB_0d91ca: mov r7,[r12]
0d91cc  add r7,#0x8
0d91d0  movbz r13,RL6
0d91d2  add r7,r13
0d91d4  movb RL7,[r7]
0d91d6  cmpb RL7,0xcbfe
0d91da  jmpa cc_NE,0x0d928c
0d91de  mov r12,r8
0d91e0  calls 0x0b7412
0d91e4  movb RL6,RL4
0d91e6  cmpb RL6,#0xff
0d91ea  jmpr cc_EQ,0x0d91fa
0d91ec  movbz r6,RL6
0d91ee  shl r6,#0x5
0d91f0  movb RL7,[r6+#0xd1fe]
0d91f4  movb 0xcbff,RL7
0d91f8  jmpr cc_UC,0x0d9202
0d91fa  LAB_0d91fa: movb RL6,[r8+#0xc81d]
0d91fe  movb 0xcbff,RL6
0d9202  LAB_0d9202: movb 0xcbfa,0xff1c
0d9206  bclr 0xfd46.0xc
0d9208  movb RL6,0xd0d1
0d920c  cmpb RL6,#0x4
0d920e  jmpr cc_NE,0x0d9214
0d9210  movb 0xd0d1,0xff1c
0d9214  LAB_0d9214: movb RL6,#0x80
0d9218  movbz r7,0xd0d1
0d921c  shl r7,#0x3
0d921e  movb [r7+#0xd0d3],RL6
0d9222  movb RL7,0xcbfc
0d9226  movbz r12,0xd0d1
0d922a  shl r12,#0x3
0d922c  movb [r12+#0xd0d4],RL7
0d9230  movb RL7,0xcbfd
0d9234  movbz r12,0xd0d1
0d9238  shl r12,#0x3
0d923a  movb [r12+#0xd0d5],RL7
0d923e  movb RL7,0xcbfe
0d9242  movbz r12,0xd0d1
0d9246  shl r12,#0x3
0d9248  movb [r12+#0xd0d6],RL7
0d924c  movb RL7,0xcbff
0d9250  movbz r12,0xd0d1
0d9254  shl r12,#0x3
0d9256  movb [r12+#0xd0d7],RL7
0d925a  movb RL7,#0x0
0d925c  movbz r12,0xd0d1
0d9260  shl r12,#0x3
0d9262  movb [r12+#0xd0d8],RL7
0d9266  movbz r12,0xd0d1
0d926a  shl r12,#0x3
0d926c  movb [r12+#0xd0d9],RL7
0d9270  movbz r12,0xd0d1
0d9274  shl r12,#0x3
0d9276  movb [r12+#0xd0da],RL7
0d927a  subb 0xd0d1,0xff1e
0d927e  movb RL1,0xd0d1
0d9282  cmpb RL1,#0x4
0d9284  jmpr cc_NE,0x0d9294
0d9286  movb 0xd0d1,0xff1c
0d928a  jmpr cc_UC,0x0d9294
0d928c  LAB_0d928c: addb RL6,#0x1
0d928e  cmpb RL6,#0x8
0d9292  jmpr cc_C,0x0d91ca
0d9294  LAB_0d9294: movb RL6,0xd0ca
0d9298  jmpr cc_NE,0x0d92be
0d929a  movb RL7,0xcbfa
0d929e  jmpr cc_EQ,0x0d92be
0d92a0  movb RL1,#0x7f
0d92a4  movb 0xd0cb,RL1
0d92a8  movb RL2,#0xa9
0d92ac  movb 0xd0cc,RL2
0d92b0  movb RL3,#0x31
0d92b4  movb 0xd0cd,RL3
0d92b8  movb RL4,#0x3
0d92ba  movb 0xd0ca,RL4
0d92be  LAB_0d92be: movb 0xcbfa,0xff1c
0d92c2  add r8,#0x1
0d92c4  mov r6,r8
0d92c6  movb 0xcbfb,RL6
0d92ca  jmpr cc_UC,0x0d92d8
0d92cc  LAB_0d92cc: add r8,#0x1
0d92ce  movbz r6,0xcbfb
0d92d2  cmp r6,r8
0d92d4  jmpa cc_UGT,0x0d9198
0d92d8  LAB_0d92d8: cmp r8,#0x76
0d92dc  jmpr cc_C,0x0d930c
0d92de  movb RL6,0xd0ca
0d92e2  jmpr cc_NE,0x0d9308
0d92e4  movb RL7,0xcbfa
0d92e8  jmpr cc_EQ,0x0d9308
0d92ea  movb RL1,#0x7f
0d92ee  movb 0xd0cb,RL1
0d92f2  movb RL2,#0xa9
0d92f6  movb 0xd0cc,RL2
0d92fa  movb RL3,#0x31
0d92fe  movb 0xd0cd,RL3
0d9302  movb RL4,#0x3
0d9304  movb 0xd0ca,RL4
0d9308  LAB_0d9308: movb 0xcbfa,0xff1c
0d930c  LAB_0d930c: movb RL6,0xcbfa
0d9310  jmpa cc_NE,0x0d970e
0d9314  jmpa cc_UC,0x0d96f0
0d9318  LAB_0d9318: jnb 0xfd7e.0x9,0x0d9320
0d931c  jmpa cc_UC,0x0d9708
0d9320  LAB_0d9320: movb RL6,0xcc00
0d9324  jmpa cc_NE,0x0d962a
0d9328  jb 0xfd7e.0xa,0x0d9330
0d932c  jnb 0xfd02.0x4,0x0d934a
0d9330  LAB_0d9330: jnb 0xfd7e.0xa,0x0d933e
0d9334  movb RL6,#0xc8
0d9338  movb 0xcc00,RL6
0d933c  jmpr cc_UC,0x0d9346
0d933e  LAB_0d933e: movb RL6,#0x64
0d9342  movb 0xcc00,RL6
0d9346  LAB_0d9346: movb RL7,#0x1
0d9348  jmpr cc_UC,0x0d935e
0d934a  LAB_0d934a: movb RL6,0xd0d2
0d934e  and r6,#0xf
0d9352  mov 0xfe0e,#0x4
0d9356  div r6
0d9358  mov r8,0xfe0e
0d935c  mov r7,r8
0d935e  LAB_0d935e: movb RL6,#0x0
0d9360  movbz r8,0xcbfb
0d9364  movb RL1,0xcbff
0d9368  andb RL1,#0x25
0d936c  jmpa cc_NE,0x0d9450
0d9370  jb 0xfd7e.0xa,0x0d9388
0d9374  jb 0xfd02.0x4,0x0d9388
0d9378  movb RL1,#0x3
0d937a  addb 0xcbfb,RL1
0d937e  movb RL2,0xcbfb
0d9382  cmpb RL2,#0xa
0d9386  jmpr cc_C,0x0d938e
0d9388  LAB_0d9388: movb RL1,#0xa
0d938a  movb 0xcbfb,RL1
0d938e  LAB_0d938e: movbz r12,0xcbfb
0d9392  cmp r12,r8
0d9394  jmpa cc_ULE,0x0d956e
0d9398  LAB_0d9398: mov r13,#0xd1fe
0d939c  mov r12,r8
0d939e  shl r12,#0x5
0d93a0  add r13,r12
0d93a2  mov r1,r13
0d93a4  movb RL1,[r1]
0d93a6  movbz r14,RL1
0d93a8  movbz r15,0xcbff
0d93ac  and r15,r14
0d93ae  jmpa cc_EQ,0x0d9442
0d93b2  movb RL1,0xd0d1
0d93b6  cmpb RL1,#0x4
0d93b8  jmpr cc_NE,0x0d93be
0d93ba  movb 0xd0d1,0xff1c
0d93be  LAB_0d93be: movb RL1,#0x81
0d93c2  movbz r14,0xd0d1
0d93c6  shl r14,#0x3
0d93c8  movb [r14+#0xd0d3],RL1
0d93cc  movb RL2,[r12+#0xd206]
0d93d0  movbz r14,0xd0d1
0d93d4  shl r14,#0x3
0d93d6  movb [r14+#0xd0d4],RL2
0d93da  movb RL2,[r12+#0xd205]
0d93de  movbz r14,0xd0d1
0d93e2  shl r14,#0x3
0d93e4  movb [r14+#0xd0d5],RL2
0d93e8  movb RL2,[r12+#0xd1fd]
0d93ec  movbz r12,0xd0d1
0d93f0  shl r12,#0x3
0d93f2  movb [r12+#0xd0d6],RL2
0d93f6  movb RL2,[r13]
0d93f8  movbz r12,0xd0d1
0d93fc  shl r12,#0x3
0d93fe  movb [r12+#0xd0d7],RL2
0d9402  movb RL2,#0x0
0d9404  movbz r12,0xd0d1
0d9408  shl r12,#0x3
0d940a  movb [r12+#0xd0d8],RL2
0d940e  movbz r12,0xd0d1
0d9412  shl r12,#0x3
0d9414  movb [r12+#0xd0d9],RL2
0d9418  movbz r12,0xd0d1
0d941c  shl r12,#0x3
0d941e  movb [r12+#0xd0da],RL2
0d9422  subb 0xd0d1,0xff1e
0d9426  addb RL6,#0x1
0d9428  add r8,#0x1
0d942a  cmpb RL6,RL7
0d942c  jmpr cc_C,0x0d9444
0d942e  movb RL3,0xd0d1
0d9432  cmpb RL3,#0x4
0d9434  jmpr cc_NE,0x0d943a
0d9436  movb 0xd0d1,0xff1c
0d943a  LAB_0d943a: mov r1,r8
0d943c  movb 0xcbfb,RL1
0d9440  jmpr cc_UC,0x0d9444
0d9442  LAB_0d9442: add r8,#0x1
0d9444  LAB_0d9444: movbz r12,0xcbfb
0d9448  cmp r12,r8
0d944a  jmpr cc_UGT,0x0d9398
0d944c  jmpa cc_UC,0x0d956e
0d9450  LAB_0d9450: movb RL1,#0xf
0d9452  addb 0xcbfb,RL1
0d9456  movb RL2,0xcbfb
0d945a  cmpb RL2,#0x77
0d945e  jmpr cc_C,0x0d9468
0d9460  movb RL3,#0x77
0d9464  movb 0xcbfb,RL3
0d9468  LAB_0d9468: movbz r12,0xcbfb
0d946c  cmp r12,r8
0d946e  jmpa cc_ULE,0x0d956e
0d9472  LAB_0d9472: mov r13,#0xc81d
0d9476  add r13,r8
0d9478  mov r1,r13
0d947a  movb RL1,[r1]
0d947c  movbz r12,RL1
0d947e  movbz r14,0xcbff
0d9482  and r14,r12
0d9484  jmpa cc_EQ,0x0d9562
0d9488  mov r12,#0x8e90
0d948c  mov r14,r8
0d948e  shl r14,#0x3
0d9490  add r12,r14
0d9492  movb RL1,0xd0d1
0d9496  cmpb RL1,#0x4
0d9498  jmpr cc_NE,0x0d949e
0d949a  movb 0xd0d1,0xff1c
0d949e  LAB_0d949e: movb RL1,#0x81
0d94a2  movbz r14,0xd0d1
0d94a6  shl r14,#0x3
0d94a8  movb [r14+#0xd0d3],RL1
0d94ac  mov r14,[r12]
0d94ae  movb RL2,[r14]
0d94b0  movbz r14,0xd0d1
0d94b4  shl r14,#0x3
0d94b6  movb [r14+#0xd0d4],RL2
0d94ba  mov r14,[r12]
0d94bc  movb RL2,[r14+#0x1]
0d94c0  movb RL3,[r12+#0x6]
0d94c4  addb RL2,RL3
0d94c6  movbz r12,0xd0d1
0d94ca  shl r12,#0x3
0d94cc  movb [r12+#0xd0d5],RL2
0d94d0  movbz r12,0xd0d1
0d94d4  shl r12,#0x3
0d94d6  movb RL2,[r12+#0xd0d4]
0d94da  jmpr cc_NE,0x0d94e4
0d94dc  movb RL2,[r12+#0xd0d5]
0d94e0  jmpa cc_EQ,0x0d9562
0d94e4  LAB_0d94e4: mov [-r0],r13
0d94e6  mov r12,r8
0d94e8  calls 0x0b7460
0d94ec  movbz r12,0xd0d1
0d94f0  shl r12,#0x3
0d94f2  movb [r12+#0xd0d6],RL4
0d94f6  mov r13,[r0+]
0d94f8  movbz r12,0xd0d1
0d94fc  shl r12,#0x3
0d94fe  movb RL1,[r12+#0xd0d6]
0d9502  jmpr cc_EQ,0x0d9516
0d9504  mov r12,r8
0d9506  calls 0x0b743c
0d950a  movbz r12,0xd0d1
0d950e  shl r12,#0x3
0d9510  movb [r12+#0xd0d7],RL4
0d9514  jmpr cc_UC,0x0d9522
0d9516  LAB_0d9516: movb RL1,[r13]
0d9518  movbz r12,0xd0d1
0d951c  shl r12,#0x3
0d951e  movb [r12+#0xd0d7],RL1
0d9522  LAB_0d9522: movb RL1,#0x0
0d9524  movbz r12,0xd0d1
0d9528  shl r12,#0x3
0d952a  movb [r12+#0xd0d8],RL1
0d952e  movbz r12,0xd0d1
0d9532  shl r12,#0x3
0d9534  movb [r12+#0xd0d9],RL1
0d9538  movbz r12,0xd0d1
0d953c  shl r12,#0x3
0d953e  movb [r12+#0xd0da],RL1
0d9542  subb 0xd0d1,0xff1e
0d9546  addb RL6,#0x1
0d9548  add r8,#0x1
0d954a  cmpb RL6,RL7
0d954c  jmpr cc_C,0x0d9564
0d954e  movb RL2,0xd0d1
0d9552  cmpb RL2,#0x4
0d9554  jmpr cc_NE,0x0d955a
0d9556  movb 0xd0d1,0xff1c
0d955a  LAB_0d955a: mov r1,r8
0d955c  movb 0xcbfb,RL1
0d9560  jmpr cc_UC,0x0d9564
0d9562  LAB_0d9562: add r8,#0x1
0d9564  LAB_0d9564: movbz r12,0xcbfb
0d9568  cmp r12,r8
0d956a  jmpa cc_UGT,0x0d9472
0d956e  LAB_0d956e: mov r1,r8
0d9570  movb 0xcbfb,RL1
0d9574  cmp r8,#0xa
0d9578  jmpr cc_C,0x0d9584
0d957a  movb RL2,0xcbff
0d957e  andb RL2,#0x25
0d9582  jmpr cc_EQ,0x0d958c
0d9584  LAB_0d9584: cmp r8,#0x77
0d9588  jmpa cc_C,0x0d970e
0d958c  LAB_0d958c: cmpb RL6,RL7
0d958e  jmpa cc_NC,0x0d970e
0d9592  movb RL6,0xd0d1
0d9596  cmpb RL6,#0x4
0d9598  jmpr cc_NE,0x0d959e
0d959a  movb 0xd0d1,0xff1c
0d959e  LAB_0d959e: movb 0xcbfa,0xff1c
0d95a2  bclr 0xfd46.0xc
0d95a4  movb RL6,0xd0d2
0d95a8  and r6,#0xf
0d95ac  jmpr cc_EQ,0x0d95b2
0d95ae  addb 0xd0d2,0xff1e
0d95b2  LAB_0d95b2: movb RL6,#0xef
0d95b6  andb 0xd0d2,RL6
0d95ba  movb RL7,#0x81
0d95be  movbz r8,0xd0d1
0d95c2  shl r8,#0x3
0d95c4  movb [r8+#0xd0d3],RL7
0d95c8  movb RL1,#0x0
0d95ca  movbz r8,0xd0d1
0d95ce  shl r8,#0x3
0d95d0  movb [r8+#0xd0d4],RL1
0d95d4  movbz r8,0xd0d1
0d95d8  shl r8,#0x3
0d95da  movb [r8+#0xd0d5],RL1
0d95de  movbz r8,0xd0d1
0d95e2  shl r8,#0x3
0d95e4  movb [r8+#0xd0d6],RL1
0d95e8  movb RL2,#0xff
0d95ec  movbz r8,0xd0d1
0d95f0  shl r8,#0x3
0d95f2  movb [r8+#0xd0d7],RL2
0d95f6  movbz r8,0xd0d1
0d95fa  shl r8,#0x3
0d95fc  movb [r8+#0xd0d8],RL1
0d9600  movbz r8,0xd0d1
0d9604  shl r8,#0x3
0d9606  movb [r8+#0xd0d9],RL1
0d960a  movbz r8,0xd0d1
0d960e  shl r8,#0x3
0d9610  movb [r8+#0xd0da],RL1
0d9614  subb 0xd0d1,0xff1e
0d9618  movb RL3,0xd0d1
0d961c  cmpb RL3,#0x4
0d961e  jmpa cc_NE,0x0d970e
0d9622  movb 0xd0d1,0xff1c
0d9626  jmpa cc_UC,0x0d970e
0d962a  LAB_0d962a: addb 0xcc00,0xff1e
0d962e  jmpa cc_UC,0x0d970e
0d9632  LAB_0d9632: movb RL6,0xd0d2
0d9636  and r6,#0xe0
0d963a  jmpr cc_EQ,0x0d9646
0d963c  movb 0xcbfa,0xff1c
0d9640  bclr 0xfd46.0xc
0d9642  jmpa cc_UC,0x0d970a
0d9646  LAB_0d9646: jnb 0xfd46.0xd,0x0d970e
0d964a  subb 0xd0d2,0xff1e
0d964e  movb RL6,#0x10
0d9652  orb 0xd0d2,RL6
0d9656  movb 0xcbfa,0xff1c
0d965a  bclr 0xfd46.0xc
0d965c  bclr 0xfd7e.0x8
0d965e  bclr 0xfd46.0xd
0d9660  movb RL7,0xd0d1
0d9664  cmpb RL7,#0x4
0d9666  jmpr cc_NE,0x0d966c
0d9668  movb 0xd0d1,0xff1c
0d966c  LAB_0d966c: movb RL6,#0x8f
0d9670  movbz r8,0xd0d1
0d9674  shl r8,#0x3
0d9676  movb [r8+#0xd0d3],RL6
0d967a  movbz r8,0xc894
0d967e  shl r8,#0x5
0d9680  movb RL7,[r8+#0xd206]
0d9684  movbz r8,0xd0d1
0d9688  shl r8,#0x3
0d968a  movb [r8+#0xd0d4],RL7
0d968e  movbz r8,0xc894
0d9692  shl r8,#0x5
0d9694  movb RL7,[r8+#0xd205]
0d9698  movbz r8,0xd0d1
0d969c  shl r8,#0x3
0d969e  movb [r8+#0xd0d5],RL7
0d96a2  movbz r8,0xc894
0d96a6  shl r8,#0x5
0d96a8  movb RL7,[r8+#0xd1fd]
0d96ac  movbz r8,0xd0d1
0d96b0  shl r8,#0x3
0d96b2  movb [r8+#0xd0d6],RL7
0d96b6  movb RL7,#0x0
0d96b8  movbz r8,0xd0d1
0d96bc  shl r8,#0x3
0d96be  movb [r8+#0xd0d7],RL7
0d96c2  movbz r8,0xd0d1
0d96c6  shl r8,#0x3
0d96c8  movb [r8+#0xd0d8],RL7
0d96cc  movbz r8,0xd0d1
0d96d0  shl r8,#0x3
0d96d2  movb [r8+#0xd0d9],RL7
0d96d6  movbz r8,0xd0d1
0d96da  shl r8,#0x3
0d96dc  movb [r8+#0xd0da],RL7
0d96e0  subb 0xd0d1,0xff1e
0d96e4  movb RL1,0xd0d1
0d96e8  cmpb RL1,#0x4
0d96ea  jmpr cc_NE,0x0d96f0
0d96ec  movb 0xd0d1,0xff1c
0d96f0  LAB_0d96f0: movb RL6,0xd0d2
0d96f4  and r6,#0xf
0d96f8  jmpr cc_EQ,0x0d96fe
0d96fa  addb 0xd0d2,0xff1e
0d96fe  LAB_0d96fe: movb RL6,#0xef
0d9702  andb 0xd0d2,RL6
0d9706  jmpr cc_UC,0x0d970e
0d9708  LAB_0d9708: bclr 0xfd7e.0x9
0d970a  LAB_0d970a: calls 0x0d9716
0d970e  LAB_0d970e: mov r6,[r0+]
0d9710  mov r7,[r0+]
0d9712  mov r8,[r0+]
0d9714  rets
*/
