#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/slab.h>  //for kmalloc() and kfree()
#include <linux/usb.h>   //for usb_control_msg()
// (------------------------Note: Please don't include libusb library--------------------------)
// TODO 0 Include necessary files to use functions like kmalloc(), kfree() and usb_control_msg()


#undef VERIFY_OCTAL_PERMISSIONS
#define VERIFY_OCTAL_PERMISSIONS(perms) (perms)

#define DRIVER_AUTHOR "RTS Student"					// TODO 1
#define DRIVER_DESC "RTS Labor - USB Driver"

#define VENDOR_ID		0x1234				// TODO 1
#define PRODUCT_ID		0x0489				// TODO 1
#define USB_ENDPOINT_IN   	0x80




/*******************************************************************************************/
/*   TODO 2 Create a usb_device_id structure with above defined Vender ID and Product ID   */
/*******************************************************************************************/

static struct usb_device_id 
rts_usb_id_table[]=
{
    {USB_DEVICE(VENDOR_ID,PRODUCT_ID)},{}
};
MODULE_DEVICE_TABLE(usb,rts_usb_id_table);

/*******************************************************************************************/
/*      				TODO 2 END					   */
/*******************************************************************************************/



struct usb_rts {
	struct usb_device *udev;
	uint8_t yellow;
	uint8_t red;
	uint8_t green;
	uint8_t button;
	uint8_t pot;
};



static int write_value(struct usb_device *udev, uint8_t val, uint8_t ind)	// Write to device
{
	int retval;
	unsigned char *buffer;
/*******************************************************************************************/
/*					TODO 3 Begin
	- Allocate 8-bytes dynamically in kernel space for 'buffer'. On failure, print an
	  error message and return -ENOMEM.
	- Write value 'val' and index 'ind' to control endpoint. Use your own defined
	  request and requesttype. Use 'buffer' created above as data. Store returned
	  value in 'retval'. On failure, print an error message.
	- Free buffer.
	- On success, return 0. On failure, return the error from retval.
*/
/*******************************************************************************************/

	//allocate 8-bytes dynamically to buffer
	buffer=kmalloc(8,GFP_KERNEL);
	if(!buffer)
	{
		printk(KERN_ERR "Failed to allocate memory for write buffer\n");
		return -ENOMEM;
	}
	retval=usb_control_msg(udev,
			       usb_sndctrlpipe(udev,0),
			       0x30,		//write
			       0x00,		//host to device (bmRequestType)
			       val,
			       ind,
			       buffer,
			       8,		//size in bytes
			       5000);		//timeout
	if(retval<0)
	{
		printk(KERN_ERR "USB control message (write) failed with error %d\n",retval);
	}
	//free buffer
	kfree(buffer);
	return (retval<0)? retval:0;



	//return 0;
/*******************************************************************************************/
/*      				TODO 3 END		  		           */
/*******************************************************************************************/
}







static int read_value(struct usb_device *udev, uint8_t index, uint8_t *where)		// Read from device
{
	int retval;
	unsigned char *buffer;
/*******************************************************************************************/
/*					TODO 4 Begin
	- Allocate 8-bytes dynamically in kernel space for 'buffer'. On failure, print an
	  error message and return -ENOMEM.
	- Read a byte in 'buffer' with value '0' and index 'index' from control endpoint.
	  Use your request and requesttype defined for reading a value in firmware. Use
	  'buffer' created above as data. Store returned value in 'retval'.  On failure,
	  print an error message.
	- Copy first byte of returned buffer in 'where'.
	- Free buffer.
	- On success, return 0. On failure, return the error from retval.
*/
/*******************************************************************************************/

	//allocate 8-bytes dynamically to buffer
	buffer=kmalloc(8,GFP_KERNEL);
	if(!buffer)
	{
		printk(KERN_ERR "Failed to allocate memory for read buffer\n");
		return -ENOMEM;
	}
	retval=usb_control_msg(udev,
			       usb_rcvctrlpipe(udev,0),
			       0x40,		//read
			       0x80,		//device to host (bmRequestType)
			       0,
			       index,
			       buffer,
			       8,		//size in bytes
			       5000);		//timeout
	if(retval<0)
	{
		printk(KERN_ERR "USB control message (read) failed with error %d\n",retval);
	}
	else
	{
		*where=buffer[0];
	}
	//free buffer
	kfree(buffer);
	return (retval<0)? retval:0;




	//return 0;
/*******************************************************************************************/
/*      				TODO 4 END		  		           */
/*******************************************************************************************/
}






static ssize_t set_red(struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	struct usb_interface *intf = to_usb_interface(dev);
	struct usb_rts *rts = usb_get_intfdata(intf);
/*******************************************************************************************/
/*					TODO 5 Begin
	- Convert the input string in buf to an 8-bit unsigned integer.
	- Store the value in the 'red' member of usb_rts.
	- Call write_value() with appropriate arguments.				   */
/*******************************************************************************************/

	//convert input string in buf to 8-bit unsigned integer
	unsigned long val;
	val=simple_strtoul(buf, NULL, 10);
	rts->red= (uint8_t)val; 	//Store the value in the 'red' member of usb_rts
	write_value(rts->udev, rts->red, 0);	//calling write_value() function	


/*******************************************************************************************/
/*      				TODO 5 END		  		           */
/*******************************************************************************************/
	return count;
}

static ssize_t set_yellow(struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	struct usb_interface *intf = to_usb_interface(dev);
	struct usb_rts *rts = usb_get_intfdata(intf);
	//convert input string in buf to 8-bit unsigned integer
	unsigned long val;
	val=simple_strtoul(buf, NULL, 10);
	rts->yellow= (uint8_t)val; 	//Store the value in the 'red' member of usb_rts
	write_value(rts->udev, rts->yellow, 1);	//calling write_value() function	
	return count;
}

static ssize_t set_green(struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
	struct usb_interface *intf = to_usb_interface(dev);
	struct usb_rts *rts = usb_get_intfdata(intf);
	//convert input string in buf to 8-bit unsigned integer
	unsigned long val;
	val=simple_strtoul(buf, NULL, 10);
	rts->green= (uint8_t)val; 	//Store the value in the 'red' member of usb_rts
	write_value(rts->udev, rts->green, 2);	//calling write_value() function	
	return count;
}

static ssize_t show_button(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct usb_interface *intf = to_usb_interface(dev);
	struct usb_rts *rts = usb_get_intfdata(intf);
	read_value(rts->udev, 0, &rts->button);
	return sprintf(buf, "%d\n",rts->button);
}

static ssize_t show_pot(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct usb_interface *intf = to_usb_interface(dev);
	struct usb_rts *rts = usb_get_intfdata(intf);
	read_value(rts->udev, 1, &rts->pot);
	return sprintf(buf, "%d\n",rts->pot);
}

/*******************************************************************************************/
/*					TODO 6 Begin
	- Create an attribute called dev_attr_red (with show() defined as NULL).	   */
/*******************************************************************************************/

static DEVICE_ATTR(red, S_IWUGO, NULL, set_red);	//S_IWUGO gives write permissions to user, group, and others
static DEVICE_ATTR(yellow, S_IWUGO, NULL, set_yellow);
static DEVICE_ATTR(green, S_IWUGO, NULL, set_green);
static DEVICE_ATTR(button, S_IRUGO, show_button, NULL);
static DEVICE_ATTR(pot, S_IRUGO, show_pot, NULL);

/*******************************************************************************************/
/*      				TODO 6 END		  		           */
/*******************************************************************************************/

static int rts_probe(struct usb_interface *interface, const struct usb_device_id *id)
{
	struct usb_device *udev = interface_to_usbdev(interface);
	struct usb_rts *dev = NULL;
	int retval = -ENOMEM;

/*******************************************************************************************/
/*					TODO 7 Begin
	NOTE: See Appendix B for APIs
	- Allocate memory dynamically in the Kernel RAM for the created device data
	  structure using kmalloc().
	- Goto 'error' label if unable to allocate memory.				   
	- Initialize the created device data structure to zero using memset().
	- Increment reference count of usb_device structure using usb_get_dev().
	- Store pointer to usb_device structure in created usb data structure.
	- Set usb interface data to created usb data structure using
	  usb_set_intfdata().
	- Get the usb_device structure from the interface structure (i.e. usb_interface.dev)
	  and create file for red LED by using the following API,
	  int device_create_file (struct device * dev, const struct device_attribute * attr);
											   */
/*******************************************************************************************/

	dev=kmalloc(sizeof(struct usb_rts), GFP_KERNEL);	//dynamic allocation in kernel RAM
	if(!dev)
	{
		goto error;
	}
	memset(dev,0,sizeof(struct usb_rts));			//initialize data structure to 0
	usb_get_dev(udev);					//increment reference count
	dev->udev = udev;	//Store pointer to usb_device structure in created usb data structure
	usb_set_intfdata(interface,dev);	//Set usb interface data to created usb data structure
	retval=device_create_file(&interface->dev, &dev_attr_red);
	if(retval)
	{
		goto error;
	}
	retval=device_create_file(&interface->dev, &dev_attr_yellow);
	if(retval)
	{
		goto error;
	}
	retval=device_create_file(&interface->dev, &dev_attr_green);
	if(retval)
	{
		goto error;
	}
	retval=device_create_file(&interface->dev, &dev_attr_button);
	if(retval)
	{
		goto error;
	}
	retval=device_create_file(&interface->dev, &dev_attr_pot);
	if(retval)
	{
		goto error;
	}

/*******************************************************************************************/
/*      				TODO 7 END		  		           */
/*******************************************************************************************/
	printk(KERN_ERR "Teensy device attached.\n");
	return 0;

error:
	kfree(dev);
	return retval;
}

static void rts_disconnect(struct usb_interface *interface)
{
	struct usb_rts *dev;

/*******************************************************************************************/
/*					TODO 8 Begin
	- Remove red LED file/attribute by using following API,
	  void device_remove_file (struct device * dev, const struct device_attribute * attr);
	- Get usb data structure from usb_interface structure.
	- Set usb_interface data to NULL.
	- Release the use of usb device structure using usb_put_dev().
	- Deallocate memory from Kernel RAM fro the device structure using kfree().
											   */
/*******************************************************************************************/

	dev=usb_get_intfdata(interface);	//get usb data struct
	device_remove_file(&interface->dev, &dev_attr_red);	//remove red LED file
	device_remove_file(&interface->dev, &dev_attr_yellow);	//remove yellow LED file
	device_remove_file(&interface->dev, &dev_attr_green);	//remove green LED file
	device_remove_file(&interface->dev, &dev_attr_button);	//remove button file
	device_remove_file(&interface->dev, &dev_attr_pot);	//remove pot file
	usb_set_intfdata(interface, NULL);	//set usb_interface to NULL
	if(dev)
	{
		usb_put_dev(dev->udev);		//Release the use of usb device structure
		kfree(dev);			//Deallocate memory from Kernel RAM from the device structure
	}



/*******************************************************************************************/
/*      				TODO 8 END		  		           */
/*******************************************************************************************/

	printk(KERN_ERR "Teensy device dettached.\n");
}

static struct usb_driver rts_driver = {
	.name =		"teensy",
	.probe =	rts_probe,						// TODO 9
	.disconnect =	rts_disconnect,						// TODO 9
	.id_table =	rts_usb_id_table,						// TODO 9
};

static int __init usb_rts_init(void)
{
	int retval = 0;

	retval = usb_register(&rts_driver);
	if (retval)
		pr_err("usb_register failed. Error number %d", retval);	// Use err() instead of pr_err() for old kernels
	return retval;
}

static void __exit usb_rts_exit(void)
{
	usb_deregister(&rts_driver);
}

module_init (usb_rts_init);
module_exit (usb_rts_exit);

MODULE_AUTHOR(DRIVER_AUTHOR);
MODULE_DESCRIPTION(DRIVER_DESC);
MODULE_LICENSE("GPL");
