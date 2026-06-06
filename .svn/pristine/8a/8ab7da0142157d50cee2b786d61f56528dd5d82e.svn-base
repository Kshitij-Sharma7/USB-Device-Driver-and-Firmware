#!/bin/bash
#Copy the usbtool folder or clone from repo https://github.com/avtolstoy/usbtool.git

# Function to display usage information

display_help() {
    
    echo "Usage: ./input_test.sh [options] <Vendor ID> <Product ID> <Request Type> <Request ID> <Index>"
    echo "Options:"
    echo "  -h, --help     Display this help message"
    echo " "
    echo "The script is used to receive data from a device. It requires 5 parameters: <Vendor ID> <Product ID> <Request Type> <Request ID> <Index>"
    echo "Numerical values are in hex (starts with 0x)"
    echo " "
    echo " "
    echo "<Vendor ID> 		: VENDOR_ID macro defined in usb_desc.h"
    echo "<Product ID> 		: PRODUCT_ID macro defined in usb_desc.h"
    echo "<Request Type> 		: This is a Write Request (0x80)"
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


cd usbtool/

sudo ./usbtool -w -v $1 -p $2 control in standard device $4 $3 $5

