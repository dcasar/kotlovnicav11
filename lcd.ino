

// To which pins are the buttons connected? 
#define SELECT_PIN 45
#define NEXT_PIN 3
#define PREV_PIN 19


// U8g2 User Interface


// Define button objects
Bounce2::Button selectBtn = Bounce2::Button();
Bounce2::Button nextBtn = Bounce2::Button();
Bounce2::Button prevBtn = Bounce2::Button();

uint8_t number_input = 3;       // variable where the user can input a number between 0 and 9
uint8_t exit_code= 0;
uint8_t bar;
uint8_t bar1;
uint8_t bar2;

uint8_t mui_hrule(mui_t *ui, uint8_t msg) 
{
  if ( msg == MUIF_MSG_DRAW ) 
  {
      u8g2.drawHLine(0, mui_get_y(ui), u8g2.getDisplayWidth());
  }
  return 0;
}

muif_t muif_list[] = 
{
  MUIF_U8G2_FONT_STYLE(0, u8g2_font_helvR08_tr),        /* regular font */
  MUIF_U8G2_FONT_STYLE(1, u8g2_font_helvB08_tr),        /* bold font */

  MUIF_RO("HR", mui_hrule),
  MUIF_U8G2_LABEL(),
  MUIF_RO("GP",mui_u8g2_goto_data),

  
  MUIF_BUTTON("GC", mui_u8g2_goto_form_w1_pi),

  /* nastavitve*/
  MUIF_U8G2_U8_MIN_MAX("NV", &sobna, 15, 30, mui_u8g2_u8_min_max_wm_mud_pi),        
  MUIF_U8G2_U8_MIN_MAX ("NZ", &povrat, 50, 80, mui_u8g2_u8_min_max_wm_mud_pi),
  MUIF_U8G2_U8_MIN_MAX_STEP("NU",&bar,30,50, 1,MUI_MMS_SHOW_VALUE, mui_u8g2_u8_bar_wm_mud_pi),
  MUIF_U8G2_U8_MIN_MAX ("NA", &sanitarna, 30, 80, mui_u8g2_u8_min_max_wm_mud_pi),

  MUIF_U8G2_U8_MIN_MAX ("NB", &t_dv_voda, 40, 80, mui_u8g2_u8_min_max_wm_mud_pi),
  MUIF_U8G2_U8_MIN_MAX ("ND", &nocna, 10, 30, mui_u8g2_u8_min_max_wm_mud_pi),

    /*rocno krmiljenje */
  MUIF_U8G2_U8_MIN_MAX ("RV", &crp_zal, 0, 1, mui_u8g2_u8_min_max_wm_mud_pi),
  MUIF_U8G2_U8_MIN_MAX ("RZ", &crp_tal_g, 0, 1, mui_u8g2_u8_min_max_wm_mud_pi),
  MUIF_U8G2_U8_MIN_MAX ("RU", &crp_rad, 0 , 1, mui_u8g2_u8_min_max_wm_mud_pi),
  MUIF_U8G2_U8_MIN_MAX ("RA", &crp_san, 0, 1, mui_u8g2_u8_min_max_wm_mud_pi),

  MUIF_U8G2_U8_MIN_MAX ("KV", &crp_obt, 0, 1, mui_u8g2_u8_min_max_wm_mud_pi),
  MUIF_U8G2_U8_MIN_MAX ("KZ", &zrac_lop, 0, 1, mui_u8g2_u8_min_max_wm_mud_pi),
  MUIF_U8G2_U8_MIN_MAX ("KU", &crp_kol, 0, 1, mui_u8g2_u8_min_max_wm_mud_pi),            
  MUIF_U8G2_U8_MIN_MAX ("KA", &mv_dim_tulj, 0, 1, mui_u8g2_u8_min_max_wm_mud_pi), 

  MUIF_U8G2_U8_MIN_MAX_STEP("DV", &bar1, 16,40, 2,MUI_MMS_SHOW_VALUE, mui_u8g2_u8_bar_wm_mud_pi),
  MUIF_U8G2_U8_MIN_MAX_STEP("DU", &bar2, 1,49, 2,MUI_MMS_SHOW_VALUE, mui_u8g2_u8_bar_wm_mud_pi),
  MUIF_U8G2_U8_MIN_MAX ("DA", &S_on, 0,  1, mui_u8g2_u8_min_max_wm_mud_pi),
  MUIF_U8G2_U8_MIN_MAX ("DZ", &S_off, 0, 1, mui_u8g2_u8_min_max_wm_mud_pi),

  MUIF_U8G2_U8_MIN_MAX ("MV", &mv1, 0, 1, mui_u8g2_u8_min_max_wm_mud_pi),
  MUIF_U8G2_U8_MIN_MAX ("MZ", &mv2, 0, 1, mui_u8g2_u8_min_max_wm_mud_pi),
  MUIF_U8G2_U8_MIN_MAX ("MU", &mv3, 0, 1, mui_u8g2_u8_min_max_wm_mud_pi),            
  MUIF_U8G2_U8_MIN_MAX ("MA", &mv4, 0, 1, mui_u8g2_u8_min_max_wm_mud_pi), 
  MUIF_U8G2_U8_MIN_MAX ("RM", &rocniNacin, 0, 1, mui_u8g2_u8_min_max_wm_mud_pi),
   /* normal text style */
  MUIF_U8G2_FONT_STYLE(0, u8g2_font_helvR08_tr),
  MUIF_VARIABLE("LV",&exit_code,mui_u8g2_btn_exit_wm_fi),
  /* input for a number between 0 to 9 */
  MUIF_U8G2_U8_MIN_MAX("IN", &number_input, 1, 3,mui_u8g2_u8_min_max_wm_mud_pi),
  MUIF_LABEL(mui_u8g2_draw_text),
  /* a button for the menu... */
  MUIF_BUTTON("GO", mui_u8g2_btn_goto_wm_fi)
};

fds_t fds_data[] = 
MUI_FORM(1)
MUI_STYLE(1)
MUI_LABEL(5, 8, "Kotlovnica")
MUI_STYLE(0)
MUI_LABEL(68, 8, "Roc:")
MUI_XY("HR", 0,11)
MUI_DATA("GP", 
MUI_10 "Nastavitve1|"
MUI_12 "Nastavitve2|"
MUI_14 "Crpalke1|"
MUI_16 "Crpalke2|"
MUI_17 "Mot_pog|"
MUI_18 "Mesalni ventil|"
MUI_20 "URA|" )
MUI_XYA("GC", 5, 24, 0) 
MUI_XYA("GC", 5, 36, 1)
MUI_XYA("GC", 5, 48, 2)
MUI_XYA("GC", 5, 60, 3)
MUI_XY("RM", 95, 8)


MUI_FORM(10)
MUI_STYLE(1)
MUI_LABEL(5, 8, "Nastavitve")
MUI_XY("HR", 0,11)
MUI_STYLE(0)
MUI_LABEL(5,23, "Sob-temp :")
MUI_LABEL(5,36, "Povratek :")
MUI_LABEL(5,49, "Dov-t-dim:")
MUI_LABEL(5,62, "Sanitarna:")
MUI_XY("NV", 65, 23)
MUI_XY("NZ", 65, 36)
MUI_XY("NU", 60, 49)
MUI_XY("NA", 65, 62)
MUI_XYAT("GO", 114, 60, 1, " Ok ")


MUI_FORM(12)
MUI_STYLE(1)
MUI_LABEL(5, 8, "Nastavitve")
MUI_XY("HR", 0,11)
MUI_STYLE(0)
MUI_LABEL(5,23, "t_dv_voda:")
MUI_LABEL(5,36, "Nocna temp:")
MUI_XY("NB", 65, 23)
MUI_XY("ND", 65, 36)
MUI_XYAT("GO", 114, 60, 1, " Ok ")

MUI_FORM(14)
MUI_STYLE(1)
MUI_LABEL(5, 8, "Manual")
MUI_XY("HR", 0,11)
MUI_STYLE(0)
MUI_LABEL(5,23, "Crp-zalog:")
MUI_LABEL(5,36, "Crp-tal-g:")
MUI_LABEL(5,49, "Crp-radia:")
MUI_LABEL(5,62, "Crp-s-vod:")
MUI_XY("RV", 65, 23)
MUI_XY("RZ", 65, 36)
MUI_XY("RU", 65, 49)
MUI_XY("RA", 65, 62)
MUI_XYAT("GO", 114, 60, 1, " Ok ")

MUI_FORM(16)
MUI_STYLE(1)
MUI_LABEL(5, 8, "Manual")
MUI_XY("HR", 0,11)
MUI_STYLE(0)
MUI_LABEL(5,23, "Crp-obtoc:")
MUI_LABEL(5,36, "Zrac-lopu:")
MUI_LABEL(5,49, "Crp-kolek:")
MUI_LABEL(5,62, "Mv-dim_t :")
MUI_XY("KV", 60, 23)
MUI_XY("KZ", 60, 36)
MUI_XY("KU", 60, 49)
MUI_XY("KA", 60, 62)
MUI_XYAT("GO", 114, 60, 1, " Ok ")

MUI_FORM(17)
MUI_STYLE(1)
MUI_LABEL(5, 8, "Manual")
MUI_XY("HR", 0,11)
MUI_STYLE(0)
MUI_LABEL(5,23, "Ventilat:")
MUI_LABEL(5,36, "P1      :")
MUI_LABEL(5,49, "P_on    :")
MUI_LABEL(5,62, "P_off   :")
MUI_XY("DV", 60, 23)
MUI_XY("DU", 60, 36)
MUI_XY("DA", 65, 49)
MUI_XY("DZ", 65, 62)
MUI_XYAT("GO", 114, 60, 1, " Ok ")


MUI_FORM(18)
MUI_STYLE(1)
MUI_LABEL(5, 8, "Manual")
MUI_XY("HR", 0,11)
MUI_STYLE(0)
MUI_LABEL(5,23, "Mv1-odpira:")
MUI_LABEL(5,36, "MV1-zapira:")
MUI_LABEL(5,49, "MV2-odpira:")
MUI_LABEL(5,62, "MV2-zapira:")
MUI_XY("MV", 65, 23)
MUI_XY("MZ", 65, 36)
MUI_XY("MU", 65, 49)
MUI_XY("MA", 65, 62)
MUI_XYAT("GO", 114, 60, 1, " Ok ")

MUI_FORM(20)
MUI_STYLE(1)
MUI_XY("SH", 0, 23)
MUI_XY("IN",68, 60)
MUI_XYT("LV",35, 60, " IZHOD ")
MUI_XYAT("GO", 103, 60, 1, "VHOD ");

// global variables for menu redraw and input event handling
uint8_t is_redraw = 1;

void btn_setup()
{
selectBtn.attach( SELECT_PIN, INPUT_PULLUP ); 
selectBtn.interval(25); // debounce interval in milliseconds
selectBtn.setPressedState(LOW);  // Indicate which state corresponds to a button press
  
nextBtn.attach( NEXT_PIN, INPUT_PULLUP ); 
nextBtn.interval(25); // debounce interval in milliseconds
nextBtn.setPressedState(LOW);  // Indicate which state corresponds to a button press

prevBtn.attach( PREV_PIN, INPUT_PULLUP ); 
prevBtn.interval(25); // debounce interval in milliseconds
prevBtn.setPressedState(LOW);  // Indicate which state corresponds to a button press
bar = dov_t_dim / 5;
bar1 = ventilator / 5;
bar2 = P1 / 5;
u8g2.begin();
u8g2.enableUTF8Print();
mui.begin(u8g2, fds_data, muif_list, sizeof(muif_list)/sizeof(muif_t));
mui.gotoForm(/* form_id= */ 1, /* initial_cursor_position= */ 0);
}


void check_events(void) 
{
selectBtn.update();
nextBtn.update();
prevBtn.update();
}

void handle_events(void) 
{
  // 0 = not pushed, 1 = pushed  
  if ( selectBtn.pressed() )  
  {
    mui.sendSelect();
    is_redraw = 1;  
  } 
  if ( nextBtn.pressed() )   
  {
    mui.nextField();
    is_redraw = 1; 
  }
  if ( prevBtn.pressed() ) 
  {
    mui.prevField();
    is_redraw = 1;
  }    
}

uint8_t izpis=1;
void ris()
{
  static uint8_t prevBar = 255;
  static uint8_t prevBar1 = 255;
  static uint8_t prevBar2 = 255;
  static uint8_t prevRocniUi = 0;
  static int prevPage = -1;
  static unsigned long prevTime = 0;
  static uint8_t prevRocniScreen = 255;
  static bool prevFormActive = false;

  if (prevBar == 255)
  {
    prevBar = bar;
    prevBar1 = bar1;
    prevBar2 = bar2;
  }

  check_events();

  /* check whether the menu is active */
  if ( mui.isFormActive() )
  {
    handle_events();

    if (rocniNacin != prevRocniUi)
    {
      if (rocniNacin == 1)
      {
        bar1 = constrain(ventilator / 5, 16, 40);
        prevBar1 = bar1;
        bar2 = constrain(P1 / 5, 1, 49);
        prevBar2 = bar2;
      }
      prevRocniUi = rocniNacin;
    }

    if (bar != prevBar)
    {
      dov_t_dim = Bar();
      prevBar = bar;
    }
    if (bar1 != prevBar1)
    {
      ventilator = Bar1();
      prevBar1 = bar1;
    }
    if (bar2 != prevBar2)
    {
      P1 = Bar2();
      prevBar2 = bar2;
    }

    /* if so, then draw the menu */
    if ( is_redraw )
    {
      u8g2.firstPage();
      do 
      {
        mui.draw();
      } while( u8g2.nextPage() );
      lightLevel = 168;
      is_redraw = 0;
    }

    /* med brskanjem po meniju ohranjamo stevec == 1 */
    stevec = 1;
    prevFormActive = true;

    /* did the user deactivate the menu? If so, start the countdown */
    izpis = number_input;
  }
  else 
  {
    /* meni ni aktiven: navigacija strani z Bounce2 (z debouncingom, brez ISR) */
    if (nextBtn.pressed())
    {
      if (stevec < 4) stevec++; else stevec = 0;
    }
    if (prevBtn.pressed())
    {
      if (stevec > 0) stevec--; else stevec = 4;
    }

    int currentPage = stevec;

    /* menu not active: show screens */
    if (currentPage <= 0)
    {
      mui.gotoForm(1, 0);
      is_redraw = 1;
      stevec = 1;
      prevFormActive = true;
    } 
    else 
    {
      izpis = currentPage;
      lightLevel = 168;

      if (lcdForceRedraw || prevFormActive || currentPage != prevPage || t10 != prevTime || rocniNacin != prevRocniScreen)
      {
        u8g2.setFont(u8g2_font_helvR08_tf);
        u8g2.firstPage();
        do 
        {
          if (currentPage == 1) { temp1(); }
          else if (currentPage == 2) { temp2(); }
          else if (currentPage == 3) { temp3(); }
          else if (currentPage == 4) { ura(); }
        } while( u8g2.nextPage() ); 

        lcdForceRedraw = false;
        prevFormActive = false;
        prevPage = currentPage;
        prevTime = t10;
        prevRocniScreen = rocniNacin;
      }
    }     
  }
}
uint8_t Bar()
{
  uint8_t a=bar * 5;
  //Serial.print("Dimnik:");
  //Serial.println(dov_t_dim);
  return a;
}
uint8_t Bar1()
{
  uint8_t b=bar1 * 5;
  //Serial.print("Ventilator:");
  //Serial.println(ventilator);
  return b;
}
uint8_t Bar2()
{
  uint8_t c=bar2 * 5;
  //Serial.print("Mot_pog:");
  //Serial.println(P1);
  return c;
}

