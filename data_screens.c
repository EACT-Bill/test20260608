#include "scene.h"

// ======================= Data Screen ===============================
const char* FieldData_Strings[] = {
    [FD_SPEED]           =  "Speed",
    [FD_REMAINING_RANGE] =  "Range",
    [FD_DISTANCE]        =  "Distance",
    [FD_TRIP_TIME]       =  "Trip time",
    [FD_CADENCE]         =  "Cadence",
    [FD_ODO]             =  "ODO",
    [FD_TIME]            =  "Time",
    [FD_CALORIES]        =  "Calories",
    [FD_ELEVATION]       =  "Elevation",
    [FD_PHONE_BATTERY]   =  "Phone battery",
    [FD_AVG_SPEED]       =  "Avg speed",
    [FD_AVG_CADENCE]     =  "Avg cadence",
    [FD_POWER]           =  "Power",
    [FD_AVG_POWER]       =  "Avg power",
    [FD_BATTERY_LEVEL]   =  "Battery level",
    [FD_BATTERY_MAIN]    =  "Main battery",
    [FD_BATTERY_SUB]     =  "Sub battery",
    [FD_HEART_RATE]      =  "Heart rate",
    [FD_MAX_SPEED]       =  "Max speed",
    [FD_MAX_POWER]       =  "Max power",
    [FD_MAX_CADENCE]     =  "Max cadence",
    [FD_FRONT_TPMS]      =  "Front Tire",
    [FD_REAR_TPMS]       =  "Rear Tire",
    [FD_NAVIGATION]      =  "Navigation"
};

DataScreen_t data_screens[DATA_SCREENS_NUM_MAX];

void Default_DataScreens(){

    for (int i = 0; i < DATA_SCREENS_NUM_MAX; i++) {
        
        if (i < DEFAULT_DATA_SCREENS_NUM) data_screens[i].enable = true;
        else                              data_screens[i].enable = false;
        data_screens[i].visible = true;
        data_screens[i].field_num = 1;

        for (int j = 0; j < FIELD_NUM_MAX; j++) {
            data_screens[i].field_data[j] = FieldData_Strings[FD_SPEED];
        }
    }

    data_screens[0].field_data[0] = FieldData_Strings[FD_SPEED];
    data_screens[1].field_data[0] = FieldData_Strings[FD_REMAINING_RANGE];
    data_screens[2].field_data[0] = FieldData_Strings[FD_DISTANCE];
    data_screens[3].field_data[0] = FieldData_Strings[FD_TRIP_TIME];
    data_screens[4].field_data[0] = FieldData_Strings[FD_CADENCE];
    data_screens[5].field_data[0] = FieldData_Strings[FD_ODO];
}

int getFieldIndex(const char* fieldName) {

    for (int i = 0; i < FD_TOTAL_NUM; i++) {
        if (strcmp(FieldData_Strings[i], fieldName) == 0) {
            return i;
        }
    }
    return -1; // Return -1 if the field name is not found
}

uint8_t getDataScreenPageNum(){

    uint8_t page_num = 0;

    for (int i = 0; i < DATA_SCREENS_NUM_MAX; i++) {
        if (data_screens[i].enable == 1 && data_screens[i].visible == 1) {
            page_num++;
        }
    }

    return page_num;
}

uint8_t rawdata[70];

uint8_t* get_DataScreen_rawdata(){

    uint8_t idx = 0;

    for (int i = 0; i < DATA_SCREENS_NUM_MAX; i++) {
        rawdata[idx + 0] = 0x30 + data_screens[i].enable;
        rawdata[idx + 1] = 0x30 + data_screens[i].visible;
        rawdata[idx + 2] = 0x30 + data_screens[i].field_num;
        rawdata[idx + 3] = 0x30 + getFieldIndex(data_screens[i].field_data[0]);
        rawdata[idx + 4] = 0x30 + getFieldIndex(data_screens[i].field_data[1]);
        rawdata[idx + 5] = 0x30 + getFieldIndex(data_screens[i].field_data[2]);
        rawdata[idx + 6] = 0x30 + getFieldIndex(data_screens[i].field_data[3]);
        idx += 7;
    }

    return rawdata;
}

void rawdata_to_DataScreen(uint8_t* rawdata){

    uint8_t idx = 0;

    for (int i = 0; i < DATA_SCREENS_NUM_MAX; i++) {
        data_screens[i].enable    = rawdata[idx + 0] - 0x30;
        data_screens[i].visible   = rawdata[idx + 1] - 0x30;
        data_screens[i].field_num = rawdata[idx + 2] - 0x30;
        data_screens[i].field_data[0] = FieldData_Strings[rawdata[idx + 3] - 0x30];
        data_screens[i].field_data[1] = FieldData_Strings[rawdata[idx + 4] - 0x30];
        data_screens[i].field_data[2] = FieldData_Strings[rawdata[idx + 5] - 0x30];
        data_screens[i].field_data[3] = FieldData_Strings[rawdata[idx + 6] - 0x30];
        idx += 7;
    }
}

// ======================= Data Screen ===============================
