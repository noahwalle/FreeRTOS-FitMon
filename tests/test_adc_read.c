/*
 * ADC Test Suite
 * Mark Day, Noah Walle, Nicholas Dewhurst 
 * ENCE464 2025
 */

#include "ADC_read.h"

#include "unity.h"
#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "tiva_mocks/adc_mock.h"
#include "tiva_mocks/sysctl_mock.h"
#include "average_mock.h"
#include "FreeRTOS_mock.h"

//*****************************************************************************
// Constants
//*****************************************************************************
#define FAKE_ADC_VALUE          0xFACCEADC 
#define FAKE_AVERAGE_VALUE      7000
#define FAKE_PTR                0x00007FF75A71F1E0
#define ADC_BUFFER_SIZE         10
#define ADC_SEQUENCE            3
#define ADC0_BASE               0x40038000  // ADC0
#define ADC_BUFFER_SIZE 10
#define ADC0_BASE               0x40038000  // ADC0

//*****************************************************************************
// forward declarations
//*****************************************************************************
static void (*handler)(void) = NULL;
static uint32_t current_goal;

//*****************************************************************************
// helper functions
//*****************************************************************************
void reset_fff(void)
{
    FFF_ADC_FAKES_LIST(RESET_FAKE);
    FFF_SYSCTL_FAKES_LIST(RESET_FAKE);
    FFF_AVERAGE_FAKES_LIST(RESET_FAKE);
    FFF_FREERTOS_MOCK_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();
    // This is required so we don't get stuck in an infinite loop
    SysCtlPeripheralReady_fake.return_val = true;
}

void assert_f1_called_before_f2(void* f1, void* f2)
{
    int8_t i_f1 = -1;
    int8_t i_f2 = -1;

    for (uint8_t i = 0; i < FFF_CALL_HISTORY_LEN; i++)
    {
        if(fff.call_history[i] == NULL)
            break;

        if (i_f1 == -1 && fff.call_history[i] == f1) i_f1 = i;
        if (i_f2 == -1 && fff.call_history[i] == f2) i_f2 = i;        
    }
    
    TEST_ASSERT(i_f1 < i_f2);
}

void given_adc_initialised_with_average_ptr(average_t* ptr)
{
    averageInit_fake.return_val = ptr;
    ADCInit();
    reset_fff();
}

void given_adc_initialised_and_adcinthandler_defined(void)
{
    ADCInit();
    handler = ADCIntRegister_fake.arg2_val;
    reset_fff();
}

/* Custom fakes */
int32_t ADCSequenceDataGet_fake_adc_value(uint32_t arg0, uint32_t arg1, uint32_t *ADC_address)
{
    (void)arg0;
    (void)arg1;
    *ADC_address = FAKE_ADC_VALUE;
    return 0;
}

size_t xStreamBufferReceive_fake_adc_value( StreamBufferHandle_t arg0,
                                            void * ADC_address,
                                            size_t arg2,
                                            TickType_t arg3 )
{
    (void)arg0;
    (void)arg2;
    (void)arg3;
    *(uint32_t*)ADC_address = FAKE_ADC_VALUE;
    return 0;
}
    
void setUp(void)
{
    reset_fff();
}

void tearDown(void)
{
    handler = NULL;
}


//*****************************************************************************
// tests
//*****************************************************************************
    void test_adc_init_enables_adc(void)
{
    // Act
    ADCInit();

    // Assert
    TEST_ASSERT_EQUAL(1, SysCtlPeripheralEnable_fake.call_count);
    TEST_ASSERT_EQUAL(SYSCTL_PERIPH_ADC0, SysCtlPeripheralEnable_fake.arg0_val);
}

void test_adc_init_initialises_adc_sequence(void)
{
    // Act
    ADCInit();

    // Assert
    TEST_ASSERT_EQUAL(1, ADCSequenceConfigure_fake.call_count);
    TEST_ASSERT_EQUAL(ADC0_BASE, ADCSequenceConfigure_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCSequenceConfigure_fake.arg1_val);  
    TEST_ASSERT_EQUAL(ADC_TRIGGER_PROCESSOR, ADCSequenceConfigure_fake.arg2_val);
    TEST_ASSERT_EQUAL(0, ADCSequenceConfigure_fake.arg3_val);
}

void test_adc_init_initialises_adc_sequence_step(void)
{
    // Act
    ADCInit();

    // Assert
    TEST_ASSERT_EQUAL(1, ADCSequenceStepConfigure_fake.call_count);
    TEST_ASSERT_EQUAL(ADC0_BASE, ADCSequenceStepConfigure_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCSequenceStepConfigure_fake.arg1_val);  
    TEST_ASSERT_EQUAL(0, ADCSequenceStepConfigure_fake.arg2_val);
    TEST_ASSERT_EQUAL((ADC_CTL_CH0 | ADC_CTL_IE | ADC_CTL_END), ADCSequenceStepConfigure_fake.arg3_val);
}

void test_adc_init_enables_adc_sequence(void)
{
    // Act
    ADCInit();

    // Assert
    TEST_ASSERT_EQUAL(1, ADCSequenceEnable_fake.call_count);
    TEST_ASSERT_EQUAL(ADC0_BASE, ADCSequenceEnable_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCSequenceEnable_fake.arg1_val);
}

void test_adc_init_registers_adc_interrupt(void)
{
    // Act
    given_adc_initialised_and_adcinthandler_defined();
    ADCInit();

    // Assert
    TEST_ASSERT_EQUAL(1, ADCIntRegister_fake.call_count);
    TEST_ASSERT_EQUAL(ADC0_BASE, ADCIntRegister_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCIntRegister_fake.arg1_val);
    TEST_ASSERT_EQUAL(handler, ADCIntRegister_fake.arg2_val);
}

void test_adc_init_enables_adc_before_other_adc_operations(void)
{
    // Act
    ADCInit();

    // Assert
    assert_f1_called_before_f2((void*)SysCtlPeripheralEnable, (void*)ADCSequenceConfigure);
    assert_f1_called_before_f2((void*)SysCtlPeripheralEnable, (void*)ADCSequenceStepConfigure);
    assert_f1_called_before_f2((void*)SysCtlPeripheralEnable, (void*)ADCSequenceEnable);
    assert_f1_called_before_f2((void*)SysCtlPeripheralEnable, (void*)ADCIntRegister);
    assert_f1_called_before_f2((void*)SysCtlPeripheralEnable, (void*)ADCIntEnable);
}

void test_adc_init_enables_adc_interrupt(void)
{    
    // Act
    ADCInit();

    // Assert
    TEST_ASSERT_EQUAL(1, ADCIntEnable_fake.call_count);
    TEST_ASSERT_EQUAL(ADC0_BASE, ADCIntEnable_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCIntEnable_fake.arg1_val);  
}

void test_adc_init_initialises_average(void)
{
    // Act
    ADCInit();

    // Assert
    // Assert that the average initialisation function is called once
    TEST_ASSERT_EQUAL(1, averageInit_fake.call_count);
    // Assert that the first argument passed is the correct buffer size
    TEST_ASSERT_EQUAL(ADC_BUFFER_SIZE, averageInit_fake.arg0_val);
}

/* Test cases - ADCPoll */
void test_adc_poll_triggers_adc(void)
{
    // Act
    ADCPoll();
    
    // Assert
    TEST_ASSERT_EQUAL(1, ADCProcessorTrigger_fake.call_count);
    TEST_ASSERT_EQUAL(ADC0_BASE, ADCProcessorTrigger_fake.arg0_val);
}

/* Test cases - ADCIntHandler */
void test_adcinthandler_reads_correct_channel(void)
{
    // Arrange
    given_adc_initialised_and_adcinthandler_defined();

    // Act
    handler(); // Call the ADCIntHandler function
    
    // Assert
    TEST_ASSERT_EQUAL(1, ADCSequenceDataGet_fake.call_count);
    TEST_ASSERT_EQUAL(ADC0_BASE, ADCSequenceDataGet_fake.arg0_val);
}

void test_adcinthandler_reads_correct_sequence(void)
{
    // Arrange
    given_adc_initialised_and_adcinthandler_defined();

    // Act
    handler(); // Call the ADCIntHandler function
    
    // Assert
    TEST_ASSERT_EQUAL(1, ADCSequenceDataGet_fake.call_count);
    TEST_ASSERT_EQUAL(ADC_SEQUENCE, ADCSequenceDataGet_fake.arg1_val);
}

void test_adcinthandler_clears_interupt(void)
{
    // Arrange
    given_adc_initialised_and_adcinthandler_defined();

    // Act
    handler(); // Call the ADCIntHandler function
    
    // Assert
    TEST_ASSERT_EQUAL(1, ADCIntClear_fake.call_count);
    TEST_ASSERT_EQUAL(ADC0_BASE, ADCIntClear_fake.arg0_val);
}

void test_adcinthandler_writes_correct_value_to_buffer(void)
{
    // Arrange    
    given_adc_initialised_and_adcinthandler_defined();
    ADCSequenceDataGet_fake.custom_fake = ADCSequenceDataGet_fake_adc_value;
    
    // Act
    handler(); // Call the ADCIntHandler function
    
    // Assert
    TEST_ASSERT_EQUAL(1, ADCSequenceDataGet_fake.call_count);
    TEST_ASSERT_EQUAL(FAKE_ADC_VALUE, *ADCSequenceDataGet_fake.arg2_val);
}

void test_average_object_is_correct_when_read(void)
{
    // Arrange
    given_adc_initialised_with_average_ptr((average_t*)FAKE_PTR);

    // Act
    ADCReadAvg();
    
    // Assert
    TEST_ASSERT_EQUAL(1, averageGet_fake.call_count);
    TEST_ASSERT_EQUAL_PTR(FAKE_PTR, averageGet_fake.arg0_val);
}

void test_ADCReadAvg_average_value_returned_is_correct(void)
{
    // Arrange
    averageGet_fake.return_val = FAKE_AVERAGE_VALUE;
    
    // Assert
    TEST_ASSERT_EQUAL(ADCReadAvg(), FAKE_AVERAGE_VALUE);
}

void test_ADCWrite_writes_to_avg_buff(void)
{
    ADCInit();
    // Arrange
    xStreamBufferReceive_fake.custom_fake = xStreamBufferReceive_fake_adc_value;

    // Act
    ADCWrite();

    // Assert
    TEST_ASSERT_EQUAL_INT((int32_t)FAKE_ADC_VALUE, averageWrite_fake.arg1_val);
}

void test_ADCWrite_writes_to_correct_object(void)
{
    // Arrange    
    given_adc_initialised_with_average_ptr((average_t*)FAKE_PTR);

    // Act
    ADCWrite();
    
    // Assert
    TEST_ASSERT_EQUAL(1, averageWrite_fake.call_count);
    TEST_ASSERT_EQUAL_PTR(FAKE_PTR, averageWrite_fake.arg0_val);
}