#!/bin/bash
#Copy the usbtool folder or clone from repo https://github.com/avtolstoy/usbtool.git

# Function to display usage information

display_help() {

    echo "Usage: ./led_test.sh [options] <Vendor ID> <Product ID> <Request ID> <Index>"
    echo "Options:"
    echo "  -h, --help     Display this help message"
    echo " "
    echo "The script is used to send data to a device. It requires 5 parameters: <Vendor ID> <Product ID> <Request ID> <Index>"
    echo "Numerical values are in hex (starts with 0x)"
    echo " "
    echo " "
    echo "<Vendor ID> 		: VENDOR_ID macro defined in usb_desc.h"
    echo "<Product ID> 		: PRODUCT_ID macro defined in usb_desc.h"
    echo "<Request ID> 		: First Byte defined in the switch case in usb_dev.c"
    echo "<Index> 		: From the switch case as defined in RTS.ino"
    echo " "
    echo " "


exit 1

}
# Check if the script is called with the help option

if [[ "$1" == "-h" || "$1" == "--help" ]]; then
    display_help
fi
##Rest of your script logic goes here
##Example: Print a message


cd usbtool/

# to send command to the device use the following line
# usbtool -w -p <Product ID> control out <type> <recipient> <request> <value> <index> 
# example below will send command to turn on LED yellow with intensity value of 100 (0-256)

sudo ./usbtool -w -v $1 -p $2 control out standard device $3 0x32 $4
sleep 1

sudo ./usbtool -w -v $1 -p $2 control out standard device $3 0x64 $4
sleep 1

sudo ./usbtool -w -v $1 -p $2 control out standard device $3 0x96 $4
sleep 1

sudo ./usbtool -w -v $1 -p $2 control out standard device $3 0xC8 $4
sleep 1

sudo ./usbtool -w -v $1 -p $2 control out standard device $3 0xFF $4
sleep 1

sudo ./usbtool -w -v $1 -p $2 control out standard device $3 0x00 $4







