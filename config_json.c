#include "scene.h"
#include "json.h"

// ================================================================================================================
// ==================== Product Info Area ==========================================
#include "nor/mmp_nor.h"
#include "ite/ug.h"
#include <string.h>

//#define NOR_FLASH_DEBUG

#define MAIN_STROAGE_ADDRESS   0x200000
#define BACKUP_STROAGE_ADDRESS 0x210000

#define BUFFER_SIZE     0x10000        // 64KB
#define MAX_HEADER_SIZE 0x10000        // 64KB

#define CHECKSUM_SIZE sizeof(uint32_t)
#define LENGTH_SIZE   sizeof(uint16_t)

static uint8_t norflsh_init = 0;

void norflash_initial(){

    SPI_PORT spi_port = SPI_0;
    SPI_CSN  spi_csn  = SPI_CSN_0;

#ifdef _WIN32
#else

    if (norflsh_init == 0) {
        norflsh_init = 1;
    }

    NorInitial(spi_port, spi_csn);
    //printf("NorInitial\n");
#endif

}

// =============== CHECKSUM simple =========================
uint32_t simple_checksum(const uint8_t *data, size_t len) {

    uint32_t checksum = 0;

    for (size_t i = 0; i < len; i++) {
        checksum += data[i];
    }

    return checksum;
}
// =============== CHECKSUM simple =========================

void write_with_checksum(uint8_t *buffer, uint8_t *data, uint32_t len) {

    if (len > (BUFFER_SIZE - CHECKSUM_SIZE - LENGTH_SIZE)) {
#ifdef NOR_FLASH_DEBUG
        printf("Data is too large to fit in the buffer.\n");
#endif
        return;
    }

    memcpy(buffer, &len, LENGTH_SIZE);
    memcpy(buffer + LENGTH_SIZE , data, len);

    uint32_t checksum = simple_checksum(buffer, len + LENGTH_SIZE);

#ifdef NOR_FLASH_DEBUG
    printf("checksum: 0x%X ", checksum);
#endif

    memcpy(buffer + (BUFFER_SIZE - CHECKSUM_SIZE), &checksum, CHECKSUM_SIZE);
}

uint8_t verify_checksum(uint8_t *buffer, uint32_t len) {

    uint32_t checksum;
    uint32_t checksum_chk;

    memcpy(&checksum, buffer + (BUFFER_SIZE - CHECKSUM_SIZE), CHECKSUM_SIZE);

    checksum_chk = simple_checksum(buffer, len - CHECKSUM_SIZE);

#ifdef NOR_FLASH_DEBUG
    printf("cksm: 0x%X, _chk: 0x%X ", checksum, checksum_chk);
#endif

    return checksum == checksum_chk;
}


uint8_t norflash_main_storage_check(){

#ifdef NOR_FLASH_DEBUG
    printf("(1.) [check] <main> : ");
#endif

    uint8_t  ret = 0;
    SPI_PORT spi_port = SPI_0;
    SPI_CSN  spi_csn  = SPI_CSN_0;

    norflash_initial();

    // ================== Main Storage =======================================================
    uint8_t *main_buffer;

    main_buffer = calloc(BUFFER_SIZE, sizeof(uint8_t));

#ifdef _WIN32
#else
    nor_flash_read(MAIN_STROAGE_ADDRESS, main_buffer, BUFFER_SIZE);
#endif

    // Verify checksum in main buffer
    if (verify_checksum(main_buffer, BUFFER_SIZE)) {
#ifdef NOR_FLASH_DEBUG
        printf("[O]\n");
#endif
        ret = 1;
    } else {
#ifdef NOR_FLASH_DEBUG
        printf("[X]\n");
#endif
    }

    free(main_buffer);
    main_buffer = NULL;
    // ================== Main Storage =======================================================

    return ret;
}

uint8_t norflash_backup_storage_check(){

#ifdef NOR_FLASH_DEBUG
    printf("(2.) [check] <backup> : ");
#endif

    uint8_t  ret = 0;
    SPI_PORT spi_port = SPI_0;
    SPI_CSN  spi_csn = SPI_CSN_0;

    norflash_initial();

    // ================== Backup Storage =======================================================
    uint8_t *backup_buffer;

    backup_buffer = calloc(BUFFER_SIZE, sizeof(uint8_t));

#ifdef _WIN32
#else
    nor_flash_read(BACKUP_STROAGE_ADDRESS, backup_buffer, BUFFER_SIZE);
#endif

    // Verify checksum in backup buffer
    if (verify_checksum(backup_buffer, BUFFER_SIZE)) {
#ifdef NOR_FLASH_DEBUG
        printf("[O]\n");
#endif
        ret = 1;
    } else {
#ifdef NOR_FLASH_DEBUG
        printf("[X]\n");
#endif
    }

    free(backup_buffer);
    backup_buffer = NULL;
    // ================== Backup Storage =======================================================

    return ret;
}

void norflash_main_storage_write(uint8_t* data_buf, uint32_t data_size){

#ifdef NOR_FLASH_DEBUG
    printf("(3.) [Write] <main> : ");
#endif

    SPI_PORT spi_port = SPI_0;
    SPI_CSN  spi_csn  = SPI_CSN_0;

    norflash_initial();

    if (data_buf != NULL) {

        //printf("data_buf != NULL\n");

        // ================== Main Storage =======================================================
        uint8_t *main_buffer;

        main_buffer = calloc(BUFFER_SIZE, sizeof(uint8_t));

        // Write data with checksum to main buffer
        write_with_checksum(main_buffer, data_buf, data_size);

#ifdef _WIN32
#else
        NorWrite(spi_port, spi_csn, MAIN_STROAGE_ADDRESS, main_buffer, BUFFER_SIZE);
#endif

        free(main_buffer);
        main_buffer = NULL;
        // ================== Main Storage =======================================================

    } else if (data_buf == NULL) {
        //printf("data_buf == NULL\n");
    }
}

void norflash_backup_storage_write(uint8_t* data_buf, uint32_t data_size){

#ifdef NOR_FLASH_DEBUG
    printf("(4.) [Write] <backup> : ");
#endif

    SPI_PORT spi_port = SPI_0;
    SPI_CSN  spi_csn  = SPI_CSN_0;

    norflash_initial();

    if (data_buf != NULL) {

        //printf("data_buf != NULL\n");

        // ================== Backup Storage =======================================================
        uint8_t *backup_buffer;

        backup_buffer = calloc(BUFFER_SIZE, sizeof(uint8_t));

        // Write data with checksum to backup buffer
        write_with_checksum(backup_buffer, data_buf, data_size);

#ifdef _WIN32
#else
        NorWrite(spi_port, spi_csn, BACKUP_STROAGE_ADDRESS, backup_buffer, BUFFER_SIZE);
#endif

        free(backup_buffer);
        backup_buffer = NULL;

    } else if (data_buf == NULL) {
        //printf("data_buf == NULL\n");
    }
    // ================== Backup Storage =======================================================

}

void norflash_main_storage_backup(){

#ifdef NOR_FLASH_DEBUG
    printf("(5.) [Copy] <main->backup> : ");
#endif

    SPI_PORT spi_port = SPI_0;
    SPI_CSN  spi_csn = SPI_CSN_0;

    norflash_initial();

    // ================== Backup Main Storage =======================================================
    uint8_t *main_buffer;

    main_buffer = calloc(BUFFER_SIZE, sizeof(uint8_t));

#ifdef _WIN32
#else
    nor_flash_read(MAIN_STROAGE_ADDRESS, main_buffer, BUFFER_SIZE);
#endif

    // Verify checksum in backup buffer
    if (verify_checksum(main_buffer, BUFFER_SIZE)) {
#ifdef NOR_FLASH_DEBUG
        printf("[O]\n");
#endif

#ifdef _WIN32
#else
        NorWrite(spi_port, spi_csn, BACKUP_STROAGE_ADDRESS, main_buffer, BUFFER_SIZE);
#endif
    } else {
#ifdef NOR_FLASH_DEBUG
        printf("[X]\n");
#endif
    }

    free(main_buffer);
    main_buffer = NULL;
    // ================== Backup Main Storage=======================================================
}

void norflash_storage_write(uint8_t* data_buf, uint32_t data_size){

    uint8_t backup, main;

#ifdef NOR_FLASH_DEBUG
    printf("(7.) =============== norflash_storage_write ========================\n");
#endif

    backup = norflash_backup_storage_check();
    main   = norflash_main_storage_check();

    // ==== 如果2個都沒有,先寫backup在寫main =======================
    if (backup == 0 && main == 0) {
        norflash_backup_storage_write(data_buf, data_size);
        norflash_main_storage_write(data_buf, data_size);
    }

    // ==== 如果backup正常,但是main壞掉了,先寫main再寫backup =======
    if (backup == 1 && main == 0) {
        norflash_main_storage_write(data_buf, data_size);
        norflash_backup_storage_write(data_buf, data_size);
    }

    // ==== 如果backup壞掉,但是main正常,先將當下的main備分到backup,寫新的main,再更新backup =======
    if (backup == 0 && main == 1) {
        norflash_main_storage_backup();
        norflash_main_storage_write(data_buf, data_size);
        norflash_backup_storage_write(data_buf, data_size);
    }

    // ==== 如果2個都正常,先寫main在寫backup =======================
    if (backup == 1 && main == 1) {
        norflash_main_storage_write(data_buf, data_size);
        norflash_backup_storage_write(data_buf, data_size);
    }

#ifdef NOR_FLASH_DEBUG
    printf("(7.) =============== norflash_storage_write ========================\n");
#endif

}

uint8_t *norflash_storage_read(){

#ifdef NOR_FLASH_DEBUG
    printf("(8.) =============== norflash_storage_read ========================\n");
#endif

    uint8_t *read_buffer = NULL;
    uint8_t backup, main;

    backup = norflash_backup_storage_check();
    main   = norflash_main_storage_check();

    SPI_PORT spi_port = SPI_0;
    SPI_CSN  spi_csn  = SPI_CSN_0;

    uint32_t read_address = 0;
    uint16_t len = 0;

    norflash_initial();

    if (main == 1 && backup == 1) {
        read_address = MAIN_STROAGE_ADDRESS;
    }
    
    if (main == 1 && backup == 0) {
        read_address = MAIN_STROAGE_ADDRESS;
    }

    if (main == 0 && backup == 1) {
        read_address = BACKUP_STROAGE_ADDRESS;
    }

    if (main == 0 && backup == 0) {
        return NULL;
    }

    if (read_address) {

#ifdef NOR_FLASH_DEBUG
        printf("(8.) [READ] read_address: 0x%X\n", read_address);
#endif

#ifdef _WIN32
#else
        nor_flash_read(read_address, (uint8_t*)&len, LENGTH_SIZE);
#endif

        if (len) {

#ifdef NOR_FLASH_DEBUG
            printf("(8.) [READ] len: %d\n", len);
#endif

            read_buffer = calloc(len + 1, sizeof(uint8_t));
#ifdef _WIN32
#else
            nor_flash_read(read_address + LENGTH_SIZE, read_buffer, len);
#endif
        }

    }

#ifdef NOR_FLASH_DEBUG
    printf("(8.) =============== norflash_storage_read ========================\n");
#endif

    return read_buffer;
}

// ==================== Product Info Area ==========================================
// ================================================================================================================

// =================================== ConfigJSON =========================================================
json_object *ConfigJSON_RAM = NULL;  // root obj

void read_ConfigJSON_FLASH_to_RAM(){

    uint8_t *read_buffer = norflash_storage_read();  // 讀取 64K Flash

    if (!read_buffer) {      //如果 ConfigJSON 不存在 建立一個新的
        ConfigJSON_RAM = json_object_new_object();

    } else if (read_buffer) { // 如果 ConfigJSON 已經存在
        ConfigJSON_RAM = json_tokener_parse(read_buffer);
        free(read_buffer);
    }
}

char* get_StringValue_from_ConfigJSON_By_KEY(char* key){

    char *ret_str = NULL;

    if (ConfigJSON_RAM) {
        json_object *readJObj = json_object_object_get(ConfigJSON_RAM, key);

        if (readJObj == NULL) {
            // 建立 "<key>" : "NULL"
            json_object *newJObj = json_object_new_string("NULL");
            json_object_object_add(ConfigJSON_RAM, key, newJObj);

            // 把 ConfigJSON_RAM 物件 轉成 String
            const char *json_write_buffer = json_object_to_json_string(ConfigJSON_RAM);

            // ConfigJSON_RAM 寫進 Flash 
            norflash_storage_write_async((uint8_t*)json_write_buffer, strlen(json_write_buffer));

            ret_str = strdup(json_object_get_string(newJObj));
            printf("<GET> [new] => %s : %s\n", key, ret_str);

        } else if (readJObj) {
            ret_str = strdup(json_object_get_string(readJObj));
            printf("<GET> [read] => %s : %s\n", key, ret_str);
        }
    }

    return ret_str;
}

void update_StringValue_to_ConfigJSON_By_KEY(char* key, char* string){

    char *old_str    = NULL;
    char *update_str = NULL;

    if (ConfigJSON_RAM) {
        json_object *readJObj = json_object_object_get(ConfigJSON_RAM, key);

        if (readJObj == NULL) {
            // 建立 "<key>" : "<string>"
            json_object *newJObj;
            if (string == NULL) newJObj = json_object_new_string("NULL");
            else                newJObj = json_object_new_string(string);
            json_object_object_add(ConfigJSON_RAM, key, newJObj);

            // 把 ConfigJSON_RAM 物件 轉成 String
            const char *json_write_buffer = json_object_to_json_string(ConfigJSON_RAM);

            // ConfigJSON_RAM 寫進 Flash
            norflash_storage_write_async((uint8_t*)json_write_buffer, strlen(json_write_buffer));

            update_str = strdup(json_object_get_string(newJObj));
            printf("<UPDATE> [new] => %s : %s\n", key, update_str);

            free(update_str);
            update_str = NULL;

        } else if (readJObj) {
            old_str = strdup(json_object_get_string(readJObj));

            if (old_str) {
                if (strcasecmp(old_str, string) == 0) {
                    //printf("<UPDATE>  {%s : %s}  No Change ^.^\n", key, old_str);
                    printf("<UPDATE>  {%s}  No Change ^.^\n", key);
                } else {
                    // 更新 "<key>" : "<string>"
                    if (string == NULL) json_object_set_string(readJObj, "NULL");
                    else                json_object_set_string(readJObj, string);

                    // 把 ConfigJSON_RAM 物件 轉成 String
                    const char *json_write_buffer = json_object_to_json_string(ConfigJSON_RAM);

                    // ConfigJSON_RAM 寫進 Flash 
                    norflash_storage_write_async((uint8_t*)json_write_buffer, strlen(json_write_buffer));

                    update_str = strdup(json_object_get_string(readJObj));
                    printf("<UPDATE> [change] {%s : %s => %s} \n", key, old_str, update_str);

                    free(update_str);
                    update_str = NULL;
                }
                free(old_str);
                old_str = NULL;
            }
        }
    }

}

int get_BooleanValue_from_ConfigJSON_By_KEY(char* key){

    int ret = -1;

    if (ConfigJSON_RAM) {
        json_object *readJObj = json_object_object_get(ConfigJSON_RAM, key);

        if (readJObj == NULL) {
            // 建立 "<key>" : false
            json_object *newJObj = json_object_new_boolean(false);
            json_object_object_add(ConfigJSON_RAM, key, newJObj);

            // 把 ConfigJSON_RAM 物件 轉成 String
            const char *json_write_buffer = json_object_to_json_string(ConfigJSON_RAM);

            // ConfigJSON_RAM 寫進 Flash
            norflash_storage_write_async((uint8_t*)json_write_buffer, strlen(json_write_buffer));

            ret = json_object_get_boolean(newJObj);
            printf("<GET> [new] => %s : %d\n", key, ret);

        } else if (readJObj) {
            ret = json_object_get_boolean(readJObj);
            printf("<GET> [read] => %s : %d\n", key, ret);
        }
    }

    return ret;
}

void update_BooleanValue_to_ConfigJSON_By_KEY(char* key, int sw){

    int old_sw    = -1;
    int update_sw = -1;

    if (ConfigJSON_RAM) {
        json_object *readJObj = json_object_object_get(ConfigJSON_RAM, key);

        if (readJObj == NULL) {
            // 建立 "<key>" : sw
            json_object *newJObj = json_object_new_boolean(sw);
            json_object_object_add(ConfigJSON_RAM, key, newJObj);

            // 把 ConfigJSON_RAM 物件 轉成 String
            const char *json_write_buffer = json_object_to_json_string(ConfigJSON_RAM);

            // ConfigJSON_RAM 寫進 Flash
            norflash_storage_write_async((uint8_t*)json_write_buffer, strlen(json_write_buffer));

            update_sw = json_object_get_boolean(newJObj);
            printf("<UPDATE> [new] => %s : %d\n", key, update_sw);

        } else if (readJObj) {

            old_sw = json_object_get_boolean(readJObj);

            if (old_sw != -1) {
                if (old_sw == sw) {
                    //printf("<UPDATE>  {%s : %d}  No Change ^.^\n", key, old_sw);
                    printf("<UPDATE>  {%s}  No Change ^.^\n", key);
                } else {
                    // 更新 "<key>" : <sw>
                    json_object_set_boolean(readJObj, sw);

                    // 把 ConfigJSON_RAM 物件 轉成 String
                    const char *json_write_buffer = json_object_to_json_string(ConfigJSON_RAM);

                    // ConfigJSON_RAM 寫進 Flash
                    norflash_storage_write_async((uint8_t*)json_write_buffer, strlen(json_write_buffer));

                    update_sw = json_object_get_boolean(readJObj);
                    printf("<UPDATE> [change] {%s : %d => %d} \n", key, old_sw, update_sw);
                }
            }
        }
    }

}

int get_IntegerValue_from_ConfigJSON_By_KEY(char* key){

    int ret = -1;

    if (ConfigJSON_RAM) {
        json_object *readJObj = json_object_object_get(ConfigJSON_RAM, key);

        if (readJObj == NULL) {
            // 建立 "<key>" : -1
            json_object *newJObj = json_object_new_int(-1);
            json_object_object_add(ConfigJSON_RAM, key, newJObj);

            // 把 ConfigJSON_RAM 物件 轉成 String
            const char *json_write_buffer = json_object_to_json_string(ConfigJSON_RAM);

            // ConfigJSON_RAM 寫進 Flash
            norflash_storage_write_async((uint8_t*)json_write_buffer, strlen(json_write_buffer));

            ret = json_object_get_int(newJObj);
            printf("<GET> [new] => %s : %d\n", key, ret);

        } else if (readJObj) {
            ret = json_object_get_int(readJObj);
            printf("<GET> [read] => %s : %d\n", key, ret);
        }
    }

    return ret;
}

void update_IntegerValue_to_ConfigJSON_By_KEY(char* key, int value){

    int old_value    = -1;
    int update_value = -1;

    if (ConfigJSON_RAM) {
        json_object *readJObj = json_object_object_get(ConfigJSON_RAM, key);

        if (readJObj == NULL) {
            // 建立 "<key>" : value
            json_object *newJObj = json_object_new_int(value);
            json_object_object_add(ConfigJSON_RAM, key, newJObj);

            // 把 ConfigJSON_RAM 物件 轉成 String
            const char *json_write_buffer = json_object_to_json_string(ConfigJSON_RAM);

            // ConfigJSON_RAM 寫進 Flash
            norflash_storage_write_async((uint8_t*)json_write_buffer, strlen(json_write_buffer));

            update_value = json_object_get_int(newJObj);
            printf("<UPDATE> [new] => %s : %d\n", key, update_value);

        } else if (readJObj) {

            old_value = json_object_get_int(readJObj);

            if (old_value == value) {
                //printf("<UPDATE>  {%s : %d}  No Change ^.^\n", key, old_value);
                printf("<UPDATE>  {%s}  No Change ^.^\n", key);
            } else {
                // 更新 "<key>" : <value>
                json_object_set_int(readJObj, value);

                // 把 ConfigJSON_RAM 物件 轉成 String
                const char *json_write_buffer = json_object_to_json_string(ConfigJSON_RAM);

                // ConfigJSON_RAM 寫進 Flash
                norflash_storage_write_async((uint8_t*)json_write_buffer, strlen(json_write_buffer));

                update_value = json_object_get_int(readJObj);
                printf("<UPDATE> [change] {%s : %d => %d} \n", key, old_value, update_value);
            }

        }
    }

}

int is_key_in_ConfigJSON(char* key){

    int ret = -1;

    if (ConfigJSON_RAM) {
        json_object *readJObj = json_object_object_get(ConfigJSON_RAM, key);

        if (readJObj == NULL) {
            ret = -1;
        } else if (readJObj) {
            ret = 1;
        }
    }

    return ret;
}
// =================================== ConfigJSON =========================================================

void nor_flash_read(uint32_t address, uint8_t* outData, uint32_t outDataSize){

    SPI_PORT spi_port = SPI_0;
    SPI_CSN  spi_csn  = SPI_CSN_0;

#ifdef _WIN32
#else
    NorInitial(spi_port, spi_csn);
#endif

    // ========================================================================

    uint8_t* read_buffer = NULL;
    int fd = -1;
    uint32_t ret, alignsize, blockcount, blocksize = 0, pos, gapsize = 0, offset = 0;

    mmpSpiSetControlMode(SPI_CONTROL_NOR);
    mmpSpiResetControl();

    fd = open(":nor", O_RDONLY, 0);

    if (fd < 0) {
        printf("Failed to open NOR Flash\n");
        while (1);
    }

    if (ioctl(fd, ITP_IOCTL_GET_BLOCK_SIZE, &blocksize)) {
        printf("get block size error\n");
        while (1);
    }

    if (ioctl(fd, ITP_IOCTL_GET_GAP_SIZE, &gapsize)) {
        printf("get gap size error\n");
        while (1);
    }

    pos        = address / (blocksize + gapsize);
    offset     = address % (blocksize + gapsize);

    //printf("1. pos:0x%X, offset: %d\n", pos, offset);

    if (offset > 0) {
        //printf("rom position 0x%X and block size 0x%X are not aligned; align to 0x%X\n", address, blocksize, (pos * blocksize));
    }

    if (lseek(fd, pos, SEEK_SET) != pos) {
        printf("seek to rom position %d error\n", pos);
        while (1);
    }

    if (blocksize > MAX_HEADER_SIZE)
        alignsize = blocksize;
    else
        alignsize = MAX_HEADER_SIZE;

    read_buffer = malloc(alignsize);

    if (!read_buffer) {
        printf("out of memory %d\n", alignsize);
        while (1);
    }

    blockcount = alignsize / blocksize;

    //printf("2. pos:0x%X, blockcount: %d, alignsize: %d\n", pos, blockcount, alignsize);

    ret = read(fd, read_buffer, blockcount);

    if (ret != blockcount) {
        printf("read rom header error: %d != %d\n", ret, blockcount);
        while (1);
    }

    //printf("Read buffer content: %s\n", read_buffer);

    if (read_buffer) {
        memcpy(outData, read_buffer + offset , outDataSize);
        free(read_buffer);
    }

    if (fd != -1) {
        close(fd);
    }
    // ========================================================================
}

void nor_flash_erase_pia(){

    SPI_PORT spi_port = SPI_0;
    SPI_CSN  spi_csn  = SPI_CSN_0;

#ifdef _WIN32
#else
    NorInitial(spi_port, spi_csn);
    NorErase(spi_port, spi_csn, MAIN_STROAGE_ADDRESS, BUFFER_SIZE + MAX_HEADER_SIZE);
#endif

    printf("nor_flash_erase_pia!\n");
}

// ======================== FLASH_WRITE_TASK ==================================
#define FLASH_WRITE_TASK_STACK_SIZE 4096

void norflash_storage_write_async(uint8_t* data_buf, uint32_t data_size){

    FLASH_WRITE_Event_t evt;

    evt.sync_data_size = data_size;
    evt.sync_data_buf  = calloc(data_size, sizeof(uint8_t));
    memcpy(evt.sync_data_buf, data_buf, data_size);

    enqueue_flash_write_Evt(evt);
}

void *flash_write_task(void *arg)
{

    initFlashWriteEvtFIFO();

    while (1) {

        FLASH_WRITE_Event_t evt;

        while (get_flash_write_evt_cnt() > 0) { // 當發現累積多個需要寫入的 flash write evt
            evt = dequeue_flash_write_Evt();

            if (evt.sync_data_buf != NULL) {
                if (get_flash_write_evt_cnt() == 0) { // 直接連續 dequeue 至最後一個 evt 進行寫入
                    norflash_storage_write(evt.sync_data_buf, evt.sync_data_size);
                    printf("norflash_storage_write() size:%d!\n", evt.sync_data_size);
                }

                free(evt.sync_data_buf);
                evt.sync_data_buf = NULL;
                evt.sync_data_size = 0;
            }
        }

        usleep(500000);    // 500ms

    }

}

void create_flash_write_task(){

    pthread_t task;
    pthread_attr_t attr;

    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_attr_setstacksize(&attr, FLASH_WRITE_TASK_STACK_SIZE);
    pthread_create(&task, &attr, flash_write_task, NULL);
}
// ======================== FLASH_WRITE_TASK ==================================


// ============================ FLASH_WRITE FIFO =======================================
pthread_mutex_t flash_write_fifo_mutex = PTHREAD_MUTEX_INITIALIZER;

// flash write event FIFO Instance define
static FLASH_WRITE_FIFO_t flash_write_evt_Fifo = {0};

// flash write event count
uint8_t get_flash_write_evt_cnt(){
    return flash_write_evt_Fifo.count;
}

// Checks if a flash write FIFO is Full.
static int isFull(FLASH_WRITE_FIFO_t *fifo) {
    return fifo->count == FLASH_WRITE_EVT_FIFO_SIZE;
}

// Checks if a flash write FIFO is Empty.
static int isEmpty(FLASH_WRITE_FIFO_t *fifo) {
    return fifo->count == 0;
}

// flash write event FIFO Initial
void initFlashWriteEvtFIFO() {

    flash_write_evt_Fifo.front = 0;
    flash_write_evt_Fifo.rear = -1;
    flash_write_evt_Fifo.count = 0;
}

// flash write event FIFO Enqueue
void enqueue_flash_write_Evt(FLASH_WRITE_Event_t evt) {

    static uint8_t full_state;  // (0: Not Full, 1: Full)

    pthread_mutex_lock(&flash_write_fifo_mutex);

    if (!isFull(&flash_write_evt_Fifo)) {
        flash_write_evt_Fifo.rear = (flash_write_evt_Fifo.rear + 1) % FLASH_WRITE_EVT_FIFO_SIZE;
        memcpy(&flash_write_evt_Fifo.arr[flash_write_evt_Fifo.rear], &evt, sizeof(FLASH_WRITE_Event_t));
        flash_write_evt_Fifo.count++;
        full_state = 0;
    } else {
        if (full_state == 0) {
            full_state = 1;
            //printf("flash write FIFO is full, enqueue operation failed.\n");
        }
    }

    pthread_mutex_unlock(&flash_write_fifo_mutex);
}

// flash write event FIFO Dequeue
FLASH_WRITE_Event_t dequeue_flash_write_Evt() {

    static uint8_t empty_state;  // (0: Not Empty, 1: Empty)
    FLASH_WRITE_Event_t ret = {0};

    pthread_mutex_lock(&flash_write_fifo_mutex);

    if (!isEmpty(&flash_write_evt_Fifo)) {
        memcpy(&ret, &flash_write_evt_Fifo.arr[flash_write_evt_Fifo.front], sizeof(FLASH_WRITE_Event_t));
        flash_write_evt_Fifo.front = (flash_write_evt_Fifo.front + 1) % FLASH_WRITE_EVT_FIFO_SIZE;
        flash_write_evt_Fifo.count--;
        empty_state = 0;
    } else {
        if (empty_state == 0) {
            empty_state = 1;
            //printf("flash write FIFO is empty, dequeue operation failed.\n");
        }
    }

    pthread_mutex_unlock(&flash_write_fifo_mutex);

    return ret;
}
// ============================ FLASH_WRITE FIFO =======================================
