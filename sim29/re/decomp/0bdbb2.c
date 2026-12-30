// obd_m06_rdy_cat @ 0bdbb2  (84 bytes)

/* Mode $06 readiness check (table 0x93188, MID $21 Catalyst): tests 0xF68A bit 0 & fault word
   [0x92786] */

undefined2 obd_m06_rdy_cat(void)

{
  ushort uVar1;
  ushort uVar2;
  char cVar3;
  undefined2 uVar4;
  
  cVar3 = obd_readiness_compute();
  if (cVar3 == '\x01') {
    uVar4 = 3;
  }
  else {
    uVar1 = v_obd_rdy_hi;
    if ((uVar1 & 1) == 1) {
      uVar4 = PSW;
      uVar1 = PSW;
      uVar2 = PSW;
      PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
      uVar1 = PSW;
      if ((uVar1 & 0x40) != 0) {
        uVar4 = PSW;
        uVar1 = PSW;
        uVar2 = PSW;
        PSW = uVar2 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
        uVar1 = PSW;
        if ((uVar1 & 0x40) == 0) {
          return 1;
        }
      }
      uVar4 = 0;
    }
    else {
      uVar4 = 2;
    }
  }
  return uVar4;
}


/* ---- disassembly ----
0bdbb2  mov [-r0],r6
0bdbb4  calls 0x0afa92
0bdbb8  movb RL6,RL4
0bdbba  cmpb RL6,#0x1
0bdbbc  jmpr cc_NE,0x0bdbc2
0bdbbe  movb RL4,#0x3
0bdbc0  jmpr cc_UC,0x0bdc02
0bdbc2  LAB_0bdbc2: mov r4,0xf688
0bdbc6  mov r5,0xf68a
0bdbca  and r4,#0x0
0bdbcc  and r5,#0x1
0bdbce  sub r4,#0x0
0bdbd0  subc r5,#0x1
0bdbd2  jmpr cc_NE,0x0bdc00
0bdbd4  mov r4,0x6786
0bdbd8  mov r5,[r4]
0bdbda  shr r5,#0x6
0bdbdc  and r5,#0x1
0bdbde  cmp r5,#0x0
0bdbe0  bmovn 0xff10.0x6,0xff10.0x3
0bdbe4  jnb 0xff10.0x6,0x0bdbf8
0bdbe8  mov r5,[r4]
0bdbea  shr r5,#0x7
0bdbec  and r5,#0x1
0bdbee  cmp r5,#0x0
0bdbf0  bmovn 0xff10.0x6,0xff10.0x3
0bdbf4  jnb 0xff10.0x6,0x0bdbfc
0bdbf8  LAB_0bdbf8: movb RL4,#0x0
0bdbfa  jmpr cc_UC,0x0bdc02
0bdbfc  LAB_0bdbfc: movb RL4,#0x1
0bdbfe  jmpr cc_UC,0x0bdc02
0bdc00  LAB_0bdc00: movb RL4,#0x2
0bdc02  LAB_0bdc02: mov r6,[r0+]
0bdc04  rets
*/
