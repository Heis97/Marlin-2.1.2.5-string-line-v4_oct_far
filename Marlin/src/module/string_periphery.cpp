#include "../MarlinCore.h"
#include "string_periphery.h"
#include "stepper.h"
#include "planner.h"
/*
#define TEMP_0_CS_PIN                     PF8   // Max31865 CS
  #define TEMP_0_SCK_PIN                    PA5
  #define TEMP_0_MISO_PIN                   PA6
  #define TEMP_0_MOSI_PIN                   PA7
*/
StringPeriphery  string_manager;
char rec_i2c_0[I2C_REC_LEN]; 
char rec_i2c_1[I2C_REC_LEN]; 
char rec_i2c_2[I2C_REC_LEN]; 
int req_count =0;

long force_0 = 0;
long force_1 = 0;
long force_2 = 0;

long string_len_0 = 0;
long string_len_1 = 0;
long string_len_2 = 0;

void StringPeriphery::init()
{

 

 #ifdef PRIMARY_PLATE
    mux_iic.begin(112U,Wire);
   delay(10);
  mcp4725_hv_v.begin();
  mcp4725_hv_v.setValue(0);
    delay(10);
 

  mux_iic.setPort(7);
  mcp4725_hv_i.begin();
  mcp4725_hv_i.setValue(4095);
  mux_iic.disablePort(7);
delay(10);
  mux_iic.setPort(6);
  mcp4725_press.begin();
  mcp4725_press.setValue(0);
  mux_iic.disablePort(6);
delay(10);
  max6675_temp_cam_ext.begin();
  max6675_temp_cam_intern_1.begin();
  max6675_temp_cam_intern_2.begin();

  pinMode(RELAY_0_PIN,OUTPUT);
  pinMode(RELAY_1_PIN,OUTPUT);
  pinMode(RELAY_2_PIN,OUTPUT);
  pinMode(RELAY_3_PIN,OUTPUT);

  digitalWrite(RELAY_0_PIN,1);
  digitalWrite(RELAY_1_PIN,1);
  digitalWrite(RELAY_2_PIN,1);
  digitalWrite(RELAY_3_PIN,1);

  analog_inp.setGain(0);
#else
    mcp4725_turbo.begin();
    mcp4725_turbo.setValue(0);
 #endif

 // mux_iic.begin();
};


float StringPeriphery::get_vel(){return 0;};

int16_t StringPeriphery::get_pos()
{int16_t pos = 0;
    //pos  = as5600_lin.readAngle();
    //Serial.println(pos);
    return pos;
};
void StringPeriphery::set_vel_lin(float v){};
void StringPeriphery::set_vel_powder(float v){};
void StringPeriphery::set_vel_gateway(float v){};
void StringPeriphery::set_turbine(float v){};
float StringPeriphery::get_temp_cam_ext()
{
    float val = max6675_temp_cam_ext.getTemperature();
    //Serial.println(val);
    return 0;
};

float StringPeriphery::get_temp_cam_intern1()
{
    float val = max6675_temp_cam_intern_1.getTemperature();
    return 0;
};

float StringPeriphery::get_temp_cam_intern2()
{
    float val = max6675_temp_cam_intern_2.getTemperature();

    return 0;
};
float StringPeriphery::get_v_hv()
{
    uint16_t val = analog_inp.readADC(1);
    return val;
};
float StringPeriphery::get_a_hv()
{
    uint16_t val = analog_inp.readADC(2);
    return val;
};
float StringPeriphery::get_v_press()
{
    uint16_t val = analog_inp.readADC(0);
    return val;
};
bool swap = false;
void StringPeriphery::idle()
{
    manage_motion();


    #ifdef PRIMARY_PLATE

    unsigned long cur_time = millis();
    unsigned long dt = (cur_time- time_measure);
    //SERIAL_ECHOLNPGM("dt",dt);
    unsigned long dt_enc = (cur_time- time_measure_enc);
    unsigned long dt_temp = (cur_time- time_measure_temp);
    if(dt>20)
    {
        time_measure = cur_time;
        moves_planned =  planner.movesplanned();        
        report_state();    
    }
    if(dt_enc>50)
     {
        time_measure_enc = cur_time;
     }

    //--------------------------------------------------------
    
    if(dt_temp>period_manage_ms)
    {
       get_request_i2c(TENSIOMETR_ARRD_0,rec_i2c_0);
        parse_data_ts(rec_i2c_0,&force_0,&string_len_0);
        force_0 -= force_off_0;
        force_0*=force_sign_0
        get_request_i2c(TENSIOMETR_ARRD_1,rec_i2c_1);
        parse_data_ts(rec_i2c_1,&force_1,&string_len_1);
        force_1 -= force_off_1;
        force_1*=force_sign_1
        get_request_i2c(TENSIOMETR_ARRD_2,rec_i2c_2);
        parse_data_ts(rec_i2c_2,&force_2,&string_len_2);
        force_2 -= force_off_2;
        force_2*=force_sign_2

       //-----------------------------------
        pressure = get_v_press();
        
        HV = get_v_hv();// mcp4725_hv_v.getValue();
        max6675_temp_cam_ext.read(); 
        max6675_temp_cam_intern_1.read(); 
        max6675_temp_cam_intern_2.read(); 
        temp_val_int1 = max6675_temp_cam_intern_1.getTemperature();
        temp_val_int2 = max6675_temp_cam_intern_2.getTemperature();
        temp_val_ext = max6675_temp_cam_ext.getTemperature();
       
        manage_heat_duty();
        time_measure_temp = cur_time;

        comp_speeds_string();

    }
    #endif
    //--------------------------------------------------------
};


int StringPeriphery::get_request_i2c(int adr, char rec_i2c[])
{
    char rec_i2c_int[I2C_REC_LEN];
    int i_m =0; 
    bool begin_data = false;
    bool end_data = false;
    Wire.requestFrom(adr,I2C_REC_LEN);
    //Serial.println("__________");
   // Serial.println(Wire.available());
    while(Wire.available() && i_m<I2C_REC_LEN) 
    {  
      int b = Wire.read();
      //Serial.println(b);
      i_m++;
      if (b == 98)
      {
        i_m = 0; 
        begin_data = true;            
      }
     
      if(begin_data && !end_data)
      {
        if(b<254)
        {
          rec_i2c_int[i_m] = (char)b;
          
          //Serial.print(rec_i2c_int[i_m] );
        }
        else
        {

          //Serial.println("  err ");
          return -1;
        }      
      } 
       if (b == 99)
      {
        end_data = true;       
      }
    }
    
    if(!begin_data || !end_data) return -1;
    //Serial.println("  ok ");
    for(int i=0; i<I2C_REC_LEN;i++)
    {
      rec_i2c[i] = rec_i2c_int[i];
    }    

    return 0;
    //Serial.println( rec_i2c);
};


void StringPeriphery::parse_data_ts(char _data[], long* force, long* string_len)
{
  int ind_d = 0;
  int ind_s = 0;
  int ind_c = 0;
   String tens_str = "";
   String enc_str = "";
  for(int i=0; i<I2C_REC_LEN;i++)
  {
    if((int)_data[i]== 100) 
    {
      ind_d = i;
    }
    if((int)_data[i]== 115) 
    {
      ind_s = i;
    }
    if((int)_data[i]== 99) 
    {
      ind_c = i;
      break;
    }
  }  
  if(ind_s<=ind_d+1) return;
  for(int i=ind_d+1; i<ind_s;i++)
  {
    tens_str+=_data[i];
  } 
  if(ind_c<=ind_s+1) return;
  for(int i=ind_s+1; i<ind_c;i++)
  {
    enc_str+=_data[i];
  } 

  *force = tens_str.toInt();
  *string_len = enc_str.toInt();
  //Serial.println(tens);
  //Serial.println(enc);
};




void StringPeriphery::set_hv_v(uint16_t v)
{
    mcp4725_hv_v.setValue(v);
    
};
void StringPeriphery::set_hv_i(uint16_t v)
{
    mux_iic.setPort(7);
    mcp4725_hv_i.setValue(v);
    mux_iic.disablePort(7);
};
void StringPeriphery::set_press(uint16_t v)
{
     mux_iic.setPort(6);
     mcp4725_press.setValue(v);
     mux_iic.disablePort(6);

};

void StringPeriphery::set_turbo(uint16_t v)
{
     mcp4725_turbo.setValue(v);
};

void StringPeriphery::set_reley_1(int v)
{
    int v_set = 0;
    if(v==0) v_set = 1;
    else v_set = 0;
    digitalWrite(RELAY_0_PIN,v_set);
    reley_1 = v;
    
};
void StringPeriphery::set_reley_2(int v)
{
   int v_set = 0;
    if(v==0) v_set = 1;
    else v_set = 0;
    digitalWrite(RELAY_1_PIN,v_set);
    reley_2 = v;
};

void StringPeriphery::set_reley_heater(int ind, int v)
{
    if(ind == 0) set_reley_1(v);
    else if(ind == 1) set_reley_2(v);
};

void StringPeriphery::set_reley_HV(int v)
{
    int v_set = 0;
    if(v==0) v_set = 1;
    else v_set = 0;
    digitalWrite(RELAY_2_PIN,v_set);
    reley_HV = v;
};
void StringPeriphery::set_reley_press(int v)
{
   int v_set = 0;
    if(v==0) v_set = 1;
    else v_set = 0;
    digitalWrite(RELAY_3_PIN,v_set);
    reley_press = v;
};

void StringPeriphery::set_heater_2(int v)
{
    digitalWrite(HEATER_2_PIN,v);
    turbo = v;
};
void StringPeriphery::set_heater_3(int v)
{
    digitalWrite(HEATER_3_PIN,v);
};

void StringPeriphery::report_state()
{
    Serial.print("string: ");
    Serial.print(temp_val_int1);
    Serial.print(" ");
    Serial.print(temp_val_int2);
    Serial.print(" ");
    Serial.print(temp_val_ext);
    Serial.print(" ");
    Serial.print(reley_1);
    Serial.print(" ");
    Serial.print(reley_2);
    Serial.print(" ");
    Serial.print(reley_HV);
    Serial.print(" ");
    Serial.print(reley_press);
    Serial.print(" ");
    Serial.print(string_len_0);
    Serial.print(" ");
    Serial.print(pressure);
    Serial.print(" ");
    Serial.print(HV);
    Serial.print(" ");
    Serial.print(turbo);
    Serial.print(" ");
    Serial.print(moves_planned);
    Serial.print(" ");
    Serial.print(time_measure);
    Serial.print(" ");
    Serial.print(duty_1);
    Serial.print(" ");
    Serial.print(duty_2);
    Serial.print(" ");
    Serial.print(force_0);
    Serial.print(" ");
    Serial.print(string_len_0);
    Serial.print(" ");
    Serial.print(force_1);
    Serial.print(" ");
    Serial.print(string_len_1);
    Serial.print(" ");
    Serial.print(force_2);
    Serial.print(" ");
    Serial.print(string_len_2);
    //Serial.print(" ");
    //Serial.print(rec_i2c);
    Serial.println(" ");
};


//float temp_dest = 0;
//int ind_sensor = 0;
//int heater_en = 0;

void StringPeriphery::manage_heat()
{
    if(heater_en == 1)
    {
        float cur_temp = 0;
        if(ind_sensor==0)
        {
            cur_temp = temp_val_ext;
            
        }
        else if(ind_sensor==1)
        {
            cur_temp = temp_val_int1;
            
        }
        else if(ind_sensor==2)
        {
            cur_temp = temp_val_int2;
        }
        else
        {
            set_reley_1(0);
            set_reley_2(0);
            return;
        }
        if(cur_temp<temp_dest+temp_hyst)
        {
            set_reley_1(1);
            set_reley_2(1);
        }
        else if(cur_temp>temp_dest-temp_hyst)
        {
            set_reley_1(0);
            set_reley_2(0);
        }
    }
    else
    {
        set_reley_1(0);
        set_reley_2(0);
    }


}
void StringPeriphery::manage_heat_duty()
{
    float temp_1 = temp_val_int1;
    float temp_2 = temp_val_int2;
    if(ind_sensor == 0)
    {
        temp_1 = temp_val_ext;
        temp_2 = temp_val_ext;  
    }
    if(heater_en == 1)
    {
        duty_1 = manage_heat_duty_single(0, temp_1,kp_1);
        duty_2 = manage_heat_duty_single(1, temp_2,kp_2);

        if(duty_1 < 0) heating_1 = false; else heating_1 = true;
        if(duty_2 < 0) heating_2 = false; else heating_2 = true;

        heat_pwm_control();
    }
    else
    {
        set_reley_1(0);
        set_reley_2(0);
    }

    
}

int StringPeriphery::manage_heat_duty_single(int ind, float temp,float kp)
{    
    bool heating = false;
    int duty = 0;
    if(temp<temp_dest+temp_hyst)
    {
        
        heating = true;
    }
    else if(temp>temp_dest-temp_hyst)
    {
        heating = false;
    }  
    else
    {
        heating = false;
    }

    if(!heating)
    {
        return -1;
    }

    duty = kp * abs(temp_dest-temp);
    if(duty>cycle_time-5) duty = cycle_time-5;
    

    return duty;
}
void StringPeriphery::heat_pwm_control()
{
    if(heating_1) heat_pwm_control_single(0, duty_counter, duty_1); else  set_reley_1(0);
    if(heating_2) heat_pwm_control_single(1, duty_counter, duty_2); else  set_reley_2(0);
    
    duty_counter++;
    if(duty_counter>cycle_time) 
    {
        duty_counter = 0;       
    }
};
void StringPeriphery::heat_pwm_control_single(int ind, int counter, int duty)
{
    if(counter==0)
    {
        set_reley_heater(ind,1);
    }
    else if(counter == duty)
    {
        set_reley_heater(ind,0);
    }

};



void StringPeriphery::set_heaters_enable(int v)
{
    heater_en = v;
};
void StringPeriphery::set_heaters_temp(float v)
{
    temp_dest = v;
};
void StringPeriphery::set_heaters_ind(int v)
{
    ind_sensor = v;
};
void StringPeriphery::set_reporting(bool state){
    reporting = state;
};


void StringPeriphery::manage_motion()
{
    int move = 0;
    feedrate_mm_s = 10;
    if(planner.movesplanned()<buff_m)
    {
        #ifdef PRIMARY_PLATE
            if(feed_pound_move == 1) { manage_axis(Y_AXIS,dir_y);    move++;  };
            if(karet_move == 1) { manage_axis(Z_AXIS,dir_z);    move++;  };
            
            //if(string_move == 1) { manage_axis(E_AXIS,dir_e);    move++;  };
            if(string_move_second_0 == 1) {manage_axis(I_AXIS,dir_a);    move++;  };
            if(string_move_second_1 == 1) { manage_axis(J_AXIS,dir_b);    move++;  };
            if(string_move_second_2 == 1) { manage_axis(K_AXIS,dir_c);    move++;  };
            if(string_move == 1) { manage_axis(U_AXIS,dir_u);    move++;  };
        #else
            if(string_vibro == 1) { k_x = manage_axis_vibro(X_AXIS,vibr_x,k_x,k_m_x,dir_x,vibr_a_x);    move++;  };
            if(gateway_move == 1) { manage_axis(Y_AXIS,dir_y);    move++;  };
            if(recuperator_move == 1) { manage_axis(Z_AXIS,dir_z);    move++;  };
        #endif
        if(move>0){
            prepare_line_to_destination(); 
        };
    }
    //}
};

int StringPeriphery::manage_axis_vibro(AxisEnum Axis,  int vibr, int k, int k_m,int dir,int _vibr_a){
    int sign = 1;

    if(vibr==1) 
    {
        if(k_m - k <= _vibr_a)
        { 
            sign=-1; 
            k = 0;
        };
    }
    destination[Axis] = current_position[Axis] + dir*sign*dist_m; 
    k++;
    return k;
};


void StringPeriphery::manage_axis(AxisEnum Axis, int dir){

    destination[Axis] = current_position[Axis] + dir*dist_m; 
};


void StringPeriphery::change_steps_mm(float steps_a,float steps_b,float steps_c,float steps_u)
{
    planner.settings.axis_steps_per_mm[I_AXIS] = steps_a;
    planner.settings.axis_steps_per_mm[J_AXIS] = steps_b;
    planner.settings.axis_steps_per_mm[K_AXIS] = steps_c;
    planner.settings.axis_steps_per_mm[U_AXIS] = steps_u;
    planner.refresh_positioning();
};


float koef_tens_a = 1;
float koef_tens_b = 1;
float koef_tens_c = 1;

float StringPeriphery::comp_one_tension(float koef_tens, float koef_v_tens, float force_cur, float force_dest,int en)
{
    if(en!=1) return koef_tens;
    float df = force_dest - force_cur;
    koef_tens +=df*koef_v_tens;
    return koef_tens;
};

void StringPeriphery::comp_speeds_string()
{
    koef_tens_a = comp_one_tension(koef_tens_a,koef_v_tens_a,(float)force_0,force_dest_a,string_move_second_0);
    koef_tens_b = comp_one_tension(koef_tens_b,koef_v_tens_b,(float)force_1,force_dest_b,string_move_second_1);
    koef_tens_c = comp_one_tension(koef_tens_c,koef_v_tens_c,(float)force_2,force_dest_c,string_move_second_2);
    steps_mm_a = koef_tens_a*speed_koef*default_steps_mm_a;
    steps_mm_b = koef_tens_b*speed_koef*default_steps_mm_b;
    steps_mm_c = koef_tens_c*speed_koef*default_steps_mm_c;
    steps_mm_u = speed_koef*default_steps_mm_u;
    change_steps_mm(steps_mm_a ,steps_mm_b ,steps_mm_c,steps_mm_u);
}
