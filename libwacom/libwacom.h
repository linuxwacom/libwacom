/*
 * Copyright © 2011 Red Hat, Inc.
 *
 * Permission to use, copy, modify, distribute, and sell this software
 * and its documentation for any purpose is hereby granted without
 * fee, provided that the above copyright notice appear in all copies
 * and that both that copyright notice and this permission notice
 * appear in supporting documentation, and that the name of Red Hat
 * not be used in advertising or publicity pertaining to distribution
 * of the software without specific, written prior permission.  Red
 * Hat makes no representations about the suitability of this software
 * for any purpose.  It is provided "as is" without express or implied
 * warranty.
 *
 * THE AUTHORS DISCLAIM ALL WARRANTIES WITH REGARD TO THIS SOFTWARE,
 * INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS, IN
 * NO EVENT SHALL THE AUTHORS BE LIABLE FOR ANY SPECIAL, INDIRECT OR
 * CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS
 * OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT,
 * NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF OR IN
 * CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 *
 * Authors:
 *	Peter Hutterer (peter.hutterer@redhat.com)
 */

/** @cond hide_from_doxygen */
#ifndef _LIBWACOM_H_
#define _LIBWACOM_H_
/** @endcond */

#include <stdint.h>
#include <stdio.h>

#if defined(__GNUC__) && ((__GNUC__ * 100 + __GNUC_MINOR__) >= 301)
#define LIBWACOM_DEPRECATED  __attribute__((deprecated))
#else
#define LIBWACOM_DEPRECATED
#endif /* __GNUC__ */

/**
 @mainpage

 @section Introduction

 libwacom is a library to identify wacom tablets and their model-specific
 features. It provides easy access to information such as "is this a
 built-in on-screen tablet", "what is the size of this model", etc.

 @section Usage
 The usage of libwacom in an application could look like this:

 <pre>
      WacomDeviceDatabase *db;
      WacomDevice *device;
      WacomError *error;

      db = libwacom_database_new();
      error = libwacom_error_new();
      device = libwacom_new_from_path(db, "/dev/input/event0", WFALLBACK_NONE, error);
      if (!device)
	   return; // should check for error here

      if (libwacom_get_integration_flags(device) & WACOM_DEVICE_INTEGRATED_SYSTEM)
	   printf("This is a built-in device\n");

      libwacom_destroy(device);
      libwacom_database_destroy(db);
 </pre>

 For a full API reference to see libwacom.h.

 @section Database

 libwacom comes with a database of models and their features in key-value
 format. If you cannot use libwacom, the files may be parsed directly. Note
 that the file format may change over time, especially in the beginning.
 */

/**
 * @defgroup context libwacom context
 * Functions to create and manage libwacom context.
 *
 * @defgroup devices libwacom devices
 * Functions to create and manage libwacom devices.
 *
 * @defgroup styli libwacom styli
 * Functions to create and manage libwacom styli.
 */

/**
 * @ingroup devices
 */
typedef struct _WacomDevice WacomDevice;

/**
 * @ingroup devices
 */
typedef struct _WacomBuilder WacomBuilder;

/**
 * @ingroup devices
 */
typedef struct _WacomMatch WacomMatch;

/**
 * @ingroup styli
 */
typedef struct _WacomStylus WacomStylus;

/**
 * @ingroup context
 */
typedef struct _WacomError WacomError;

/**
 * @ingroup context
 */
typedef struct _WacomDeviceDatabase WacomDeviceDatabase;

/**
 * @ingroup styli
 */
#define WACOM_STYLUS_FALLBACK_ID 0xfffff
/**
 * @ingroup styli
 */
#define WACOM_ERASER_FALLBACK_ID 0xffffe

/**
 * Possible error codes.
 *
 * @ingroup context
 */
enum WacomErrorCode {
	WERROR_NONE,          /**< No error has occurred */
	WERROR_BAD_ALLOC,     /**< Allocation error */
	WERROR_INVALID_PATH,  /**< A path specified is invalid */
	WERROR_INVALID_DB,    /**< The passed DB is invalid */
	WERROR_BAD_ACCESS,    /**< Invalid permissions to access the path */
	WERROR_UNKNOWN_MODEL, /**< Unsupported/unknown device */
	WERROR_BUG_CALLER,    /**< A bug in the caller */
};

/**
 * Bus types for tablets.
 *
 * @ingroup devices
 */
typedef enum {
	WBUSTYPE_UNKNOWN,   /**< Unknown/unsupported bus type */
	WBUSTYPE_USB,       /**< USB tablet */
	WBUSTYPE_SERIAL,    /**< Serial tablet */
	WBUSTYPE_BLUETOOTH, /**< Bluetooth tablet */
	WBUSTYPE_I2C,       /**< I2C tablet */
	WBUSTYPE_SPI,       /**< SPI tablet */
} WacomBusType;

/**
 * Tablet integration.
 *
 * @ingroup devices
 */
typedef enum {
	WACOM_DEVICE_INTEGRATED_NONE = 0,
	/**
	 * The device is integrated into a display
	 * like the Wacom Cintiq series.
	 */
	WACOM_DEVICE_INTEGRATED_DISPLAY = (1 << 0),
	/**
	 * This flag is almost always used together
	 * with @ref WACOM_DEVICE_INTEGRATED_DISPLAY
	 * and indicates that the device is a built-in
	 * device such as a Wacom tablet in the screen
	 * of a laptop.
	 */
	WACOM_DEVICE_INTEGRATED_SYSTEM = (1 << 1),
	/**
	 * The device is an external pad
	 * like the Wacom ExpressKey Remote.
	 */
	WACOM_DEVICE_INTEGRATED_REMOTE = (1 << 2),
} WacomIntegrationFlags;

/**
 * Classes of devices.
 *
 * @deprecated This enum should no longer be used. The classes are not
 * fine-grained or reliable enough to be useful.
 *
 * @ingroup devices
 */
typedef enum {
	WCLASS_UNKNOWN,      /**< Unknown/unsupported device class */
	WCLASS_INTUOS3,      /**< Any Intuos3 series */
	WCLASS_INTUOS4,      /**< Any Intuos4 series */
	WCLASS_INTUOS5,      /**< Any Intuos5 series */
	WCLASS_CINTIQ,       /**< Any Cintiq device */
	WCLASS_BAMBOO,       /**< Any Bamboo device */
	WCLASS_GRAPHIRE,     /**< Any Graphire device */
	WCLASS_ISDV4,        /**< Any serial ISDV4 device */
	WCLASS_INTUOS,       /**< Any Intuos series */
	WCLASS_INTUOS2,      /**< Any Intuos2 series */
	WCLASS_PEN_DISPLAYS, /**< Any "interactive pen display" */
	WCLASS_REMOTE,       /**< Any Wacom Remote */
} WacomClass;

/**
 * Class of stylus
 *
 * @ingroup styli
 */
typedef enum {
	WSTYLUS_UNKNOWN,
	WSTYLUS_GENERAL,
	WSTYLUS_INKING,
	WSTYLUS_AIRBRUSH,
	WSTYLUS_CLASSIC,
	WSTYLUS_MARKER,
	WSTYLUS_STROKE,
	WSTYLUS_PUCK,
	WSTYLUS_3D,
	WSTYLUS_MOBILE,
} WacomStylusType;

/**
 * Type of eraser on a stylus
 *
 * @ingroup styli
 */
typedef enum {
	WACOM_ERASER_UNKNOWN,
	WACOM_ERASER_NONE,   /**< No eraser is present on the stylus */
	WACOM_ERASER_INVERT, /**< Eraser is a separate tool on the opposite end of the
				stylus */
	WACOM_ERASER_BUTTON, /**< Eraser is a button alongside any other stylus buttons
			      */
} WacomEraserType;

/**
 * Capabilities of the various tablet buttons
 *
 * @ingroup devices
 */
typedef enum {
	WACOM_BUTTON_NONE = 0,
	WACOM_BUTTON_POSITION_LEFT = (1 << 1),
	WACOM_BUTTON_POSITION_RIGHT = (1 << 2),
	WACOM_BUTTON_POSITION_TOP = (1 << 3),
	WACOM_BUTTON_POSITION_BOTTOM = (1 << 4),
	WACOM_BUTTON_RING_MODESWITCH = (1 << 5),
	WACOM_BUTTON_RING2_MODESWITCH = (1 << 6),
	WACOM_BUTTON_TOUCHSTRIP_MODESWITCH = (1 << 7),
	WACOM_BUTTON_TOUCHSTRIP2_MODESWITCH = (1 << 8),
	WACOM_BUTTON_OLED = (1 << 9),
	WACOM_BUTTON_DIAL_MODESWITCH = (1 << 10),
	WACOM_BUTTON_DIAL2_MODESWITCH = (1 << 11),
	WACOM_BUTTON_MODESWITCH =
		(WACOM_BUTTON_RING_MODESWITCH | WACOM_BUTTON_RING2_MODESWITCH |
		 WACOM_BUTTON_TOUCHSTRIP_MODESWITCH |
		 WACOM_BUTTON_TOUCHSTRIP2_MODESWITCH | WACOM_BUTTON_DIAL_MODESWITCH |
		 WACOM_BUTTON_DIAL2_MODESWITCH),
	WACOM_BUTTON_DIRECTION =
		(WACOM_BUTTON_POSITION_LEFT | WACOM_BUTTON_POSITION_RIGHT |
		 WACOM_BUTTON_POSITION_TOP | WACOM_BUTTON_POSITION_BOTTOM),
	WACOM_BUTTON_RINGS_MODESWITCH =
		(WACOM_BUTTON_RING_MODESWITCH | WACOM_BUTTON_RING2_MODESWITCH),
	WACOM_BUTTON_TOUCHSTRIPS_MODESWITCH = (WACOM_BUTTON_TOUCHSTRIP_MODESWITCH |
					       WACOM_BUTTON_TOUCHSTRIP2_MODESWITCH),
	WACOM_BUTTON_DIALS_MODESWITCH =
		(WACOM_BUTTON_DIAL_MODESWITCH | WACOM_BUTTON_DIAL2_MODESWITCH),
} WacomButtonFlags;

/**
 * Axis type for a stylus. Note that x/y is implied.
 *
 * @ingroup styli
 */
typedef enum {
	WACOM_AXIS_TYPE_NONE = 0,
	/** Tilt in x and y direction */
	WACOM_AXIS_TYPE_TILT = (1 << 1),
	/** Rotation in the z-axis */
	WACOM_AXIS_TYPE_ROTATION_Z = (1 << 2),
	/** Distance to surface */
	WACOM_AXIS_TYPE_DISTANCE = (1 << 3),
	/** Tip pressure */
	WACOM_AXIS_TYPE_PRESSURE = (1 << 4),
	/** A absolute-position slider like the wheel on the airbrush */
	WACOM_AXIS_TYPE_SLIDER = (1 << 5),
} WacomAxisTypeFlags;

/**
 * @ingroup devices
 */
typedef enum { WFALLBACK_NONE = 0, WFALLBACK_GENERIC = 1 } WacomFallbackFlags;

/**
 * @ingroup devices
 */
typedef enum {
	WCOMPARE_NORMAL = 0,         /**< compare the device only */
	WCOMPARE_MATCHES = (1 << 1), /**< compare all possible matches too */
} WacomCompareFlags;

/**
 * @ingroup devices
 */
typedef enum {
	WACOM_STATUS_LED_UNAVAILABLE = -1,
	WACOM_STATUS_LED_RING = 0,
	WACOM_STATUS_LED_RING2 = 1,
	WACOM_STATUS_LED_TOUCHSTRIP = 2,
	WACOM_STATUS_LED_TOUCHSTRIP2 = 3,
	WACOM_STATUS_LED_DIAL = 4,
	WACOM_STATUS_LED_DIAL2 = 5,
} WacomStatusLEDs;

typedef enum {
	IGNORE_ALIASES = 0,
	ONLY_ALIASES = 1,
} AliasStatus;
/**
 * @ingroup devices
 *
 * Defines the mode a button with @ref WACOM_BUTTON_RING_MODESWITCH,
 * @ref WACOM_BUTTON_RING2_MODESWITCH, @ref WACOM_BUTTON_TOUCHSTRIP_MODESWITCH,
 * @ref WACOM_BUTTON_TOUCHSTRIP2_MODESWITCH, @ref WACOM_BUTTON_DIAL_MODESWITCH
 * or @ref WACOM_BUTTON_DIAL2_MODESWITCH switches to.
 *
 * Positive values in this enum are used to signify the mode number. A tablet may
 * support more than the 4 modes defined here, callers should use the numerical
 * value of this enum to determine the mode number.
 */
typedef enum {
	WACOM_MODE_SWITCH_NEXT = -1,
	WACOM_MODE_SWITCH_0 = 0,
	WACOM_MODE_SWITCH_1 = 1,
	WACOM_MODE_SWITCH_2 = 2,
	WACOM_MODE_SWITCH_3 = 3,
	/* further modes are numerical only */
} WacomModeSwitch;

/**
 * Allocate a new structure for error reporting.
 *
 * @return A newly allocated error structure or NULL if the allocation
 * failed.
 *
 * @ingroup context
 */
WacomError *
libwacom_error_new(void);

/**
 * Free the error and associated memory.
 * Resets error to NULL.
 *
 * @param error A reference to a error struct.
 * @see libwacom_error_new
 *
 * @ingroup context
 */
void
libwacom_error_free(WacomError **error);

/**
 * @return The code for this error.
 *
 * @ingroup context
 */
enum WacomErrorCode
libwacom_error_get_code(WacomError *error);

/**
 * @return A human-readable message for this error
 *
 * @ingroup context
 */
const char *
libwacom_error_get_message(WacomError *error);

/**
 * Loads the Tablet and Stylus databases, to be used
 * in libwacom_new_*() functions.
 *
 * @return A new database or NULL on error.
 *
 * @ingroup context
 */
WacomDeviceDatabase *
libwacom_database_new(void);

/**
 * Loads the Tablet and Stylus databases, to be used
 * in libwacom_new_*() functions, from the datadir
 * given in the argument. This is only useful for diagnostics
 * applications.
 *
 * The datadir must contain the libwacom .tablet files and optionally
 * a layouts/ subdirectory for the svg files if any of the .tablet
 * files references an svg.
 *
 * datadir may be a colon-separated list of directories.
 *
 * @return A new database or NULL on error.
 *
 * @ingroup context
 */
WacomDeviceDatabase *
libwacom_database_new_for_path(const char *datadir);

/**
 * Free all memory used by the database.
 *
 * This call is equivalent to libwacom_database_unref() and
 * assumes the caller only has one reference to the database.
 * If the caller obtained multiple references using
 * libwacom_database_ref(), libwacom_database_unref() should
 * be used instead.
 *
 * @param db A Tablet and Stylus database.
 *
 * @ingroup context
 */
void
libwacom_database_destroy(WacomDeviceDatabase *db);

/**
 * Increase the refcount of the database by one.
 *
 * @param db A Tablet and Stylus database.
 * @return The database passed in as argument.
 *
 * @ingroup context
 * @since 2.19
 */
WacomDeviceDatabase *
libwacom_database_ref(WacomDeviceDatabase *db);

/**
 * Decrease the refcount of the database by one.
 * Once the refcount hits zero, all memory used by
 * the database is released.
 *
 * @param db A Tablet and Stylus database.
 * @return Always NULL.
 *
 * @ingroup context
 * @since 2.19
 */
WacomDeviceDatabase *
libwacom_database_unref(WacomDeviceDatabase *db);

/**
 * Create a new device reference for the given builder.
 * In case of error, NULL is returned and the error is set to the
 * appropriate value.
 *
 * The behavior for unset values in the builder is as follows:
 * - if the bus is WBUSTYPE_UNKNOWN but product and vendor ID are set
 *   (and optionally device name, match name, and/or uniq), all known bus types
 *   are tested until a match is found (if any)
 * - if the device name is set but all other values are empty the behavior
 *   matches libwacom_new_from_name(), i.e. the name alone will be
 *   used as lookup
 * - if the uniq is set but all other values are empty the only the uniq
 *   string will be used for lookup
 *   device is the first with a corresponding uniq match.
 * - if one of vendor or product id is zero and the other one is nonzero,
 *   no match will be found and the fallback device (if requested) is
 *   returned
 *
 * @param db A device database
 * @param builder A builder specifying the known fields for this device.
 * @param fallback Whether we should create a generic if model is unknown
 * @param error If not NULL, set to the error if any occurs
 *
 * @return A new reference to this device or NULL on error.
 *
 * @ingroup devices
 */
WacomDevice *
libwacom_new_from_builder(const WacomDeviceDatabase *db,
			  const WacomBuilder *builder,
			  WacomFallbackFlags fallback,
			  WacomError *error);

/**
 * Create a new device reference from the given device path.
 * In case of error, NULL is returned and the error is set to the
 * appropriate value.
 *
 * @param db A device database
 * @param path A device path in the form of e.g. /dev/input/event0
 * @param fallback Whether we should create a generic if model is unknown
 * @param error If not NULL, set to the error if any occurs
 *
 * @return A new reference to this device or NULL on error.
 *
 * @ingroup devices
 */
WacomDevice *
libwacom_new_from_path(const WacomDeviceDatabase *db,
		       const char *path,
		       WacomFallbackFlags fallback,
		       WacomError *error);

/**
 * Create a new device reference from the given vendor/product IDs.
 * In case of error, NULL is returned and the error is set to the
 * appropriate value.
 *
 * @note The term "usbid" is misleading, this function will return
 * devices with matching ids on the USB, Bluetooth or i2c bus.
 *
 * @param db A device database
 * @param vendor_id The vendor ID of the device
 * @param product_id The product ID of the device
 * @param error If not NULL, set to the error if any occurs
 *
 * @return A new reference to this device or NULL on error.
 *
 * @ingroup devices
 */
WacomDevice *
libwacom_new_from_usbid(const WacomDeviceDatabase *db,
			int vendor_id,
			int product_id,
			WacomError *error);

/**
 * Create a new device reference from the given name.
 * In case of error, NULL is returned and the error is set to the
 * appropriate value.
 *
 * @param db A device database
 * @param name The name identifying the device
 * @param error If not NULL, set to the error if any occurs
 *
 * @return A new reference to this device or NULL on error.
 *
 * @ingroup devices
 */
WacomDevice *
libwacom_new_from_name(const WacomDeviceDatabase *db,
		       const char *name,
		       WacomError *error);

/**
 * Returns the list of devices in the given database.
 *
 * @param db A device database
 * @param error If not NULL, set to the error if any occurs
 *
 * @return A NULL terminated list of pointers to all the devices inside the
 * database.
 * The content of the list is owned by the database and should not be
 * modified or freed. Use free() to free the list.
 *
 * @ingroup devices
 */
WacomDevice **
libwacom_list_devices_from_database(const WacomDeviceDatabase *db,
				    WacomError *error);

/**
 * Returns the list of styli in the given database.
 *
 * @param db A device database
 * @param error If not NULL, set to the error if any occurs
 *
 * @return A NULL terminated list of pointers to all the styli inside the
 * database, sorted by vendor ID and tool ID.
 * The content of the list is owned by the database and should not be
 * modified or freed. Use free() to free the list.
 *
 * @since 2.19
 * @ingroup styli
 */
const WacomStylus **
libwacom_list_styli_from_database(const WacomDeviceDatabase *db,
				  WacomError *error);

/**
 * Print the description of this device to the given file.
 *
 * @param fd The file descriptor to print to
 * @param device The device to print the description for.
 *
 * @ingroup devices
 */
void
libwacom_print_device_description(int fd,
				  const WacomDevice *device);

/**
 * Remove the device and free all memory and references to it.
 *
 * @param device The device to delete
 *
 * @ingroup devices
 */
void
libwacom_destroy(WacomDevice *device);

/**
 * Compare the two devices for equal-ness.
 *
 * @param a The first device
 * @param b The second device
 * @param flags Flags to dictate what constitutes a match
 *
 * @return 0 if the devices are identical, nonzero otherwise
 *
 * @ingroup devices
 */
int
libwacom_compare(const WacomDevice *a,
		 const WacomDevice *b,
		 WacomCompareFlags flags);

/**
 * @param device The tablet to query
 * @return The class of the device
 *
 * @deprecated This function should no longer be used. The classes are not
 * fine-grained or reliable enough to be useful.
 *
 * @ingroup devices
 */
LIBWACOM_DEPRECATED
WacomClass
libwacom_get_class(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return The human-readable name for this device
 *
 * @ingroup devices
 */
const char *
libwacom_get_name(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return The vendor-specific model name (e.g. CTE-650 for a Bamboo Fun), or NULL if
 * none is set
 *
 * @ingroup devices
 */
const char *
libwacom_get_model_name(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return The full filename including path to the SVG layout of the device
 * if available, or NULL otherwise
 *
 * @ingroup devices
 */
const char *
libwacom_get_layout_filename(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return The numeric vendor ID for this device
 *
 * @bug The return value is a signed int but libwacom_match_get_vendor_id()
 * returns an unsigned int. This may cause compiler warnings, but the
 * effective range for vendor IDs is 16-bit only anyway.
 *
 * @ingroup devices
 */
int
libwacom_get_vendor_id(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return The current match string used for this device (if set) or the first
 * match string in the tablet definition.
 *
 * @ingroup devices
 */
const char *
libwacom_get_match(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return A pointer to the null-terminated list of possible matches for this device. Do
 * not modify this pointer or any content!
 *
 * @ingroup devices
 */
const WacomMatch **
libwacom_get_matches(const WacomDevice *device);

/**
 * Return the match string of the paired device for this device. A paired
 * device is a device with a different match string but that shares the
 * physical device with this device.
 *
 * If the return value is NULL, no device is paired with this device or all
 * paired devices have the same WacomMatch as this device.
 *
 * The returned device may not be a libwacom device itself.
 *
 * @param device The tablet to query
 * @return A pointer to paired device for this device. Do not
 * modify this pointer or any content!
 *
 * @ingroup devices
 */
const WacomMatch *
libwacom_get_paired_device(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return The numeric product ID for this device
 *
 * @bug The return value is a signed int but libwacom_match_get_product_id()
 * returns an unsigned int. This may cause compiler warning, but the
 * effective range for product IDs is 16-bit only anyway.
 *
 * @ingroup devices
 */
int
libwacom_get_product_id(const WacomDevice *device);

/**
 * Retrieve the width of the device. This is the width of the usable area as
 * advertised, not the total size of the physical tablet. For e.g. an
 * Intuos4 6x9 this will return 9.
 *
 * @param device The tablet to query
 * @return The width of this device in inches
 *
 * @ingroup devices
 */
int
libwacom_get_width(const WacomDevice *device);

/**
 * Retrieve the height of the device. This is the height of the usable area as
 * advertised, not the total size of the physical tablet. For e.g. an
 * Intuos4 6x9 this will return 6.
 *
 * @param device The tablet to query
 * @return The height of this device in inches
 *
 * @ingroup devices
 */
int
libwacom_get_height(const WacomDevice *device);

/**
 * Retrieve the width of the device in mm. This is the width of the usable
 * area as advertised, not the total size of the physical tablet.
 *
 * @param device The tablet to query
 * @return The width of this device in mm
 *
 * @since 2.19
 * @ingroup devices
 */
int
libwacom_get_width_mm(const WacomDevice *device);

/**
 * Retrieve the height of the device in mm. This is the height of the usable
 * area as advertised, not the total size of the physical tablet.
 *
 * @param device The tablet to query
 * @return The height of this device in mm
 *
 * @since 2.19
 * @ingroup devices
 */
int
libwacom_get_height_mm(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return non-zero if the device supports styli or zero otherwise
 *
 * @ingroup devices
 */
int
libwacom_has_stylus(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return non-zero if the device supports touch or zero otherwise
 *
 * @ingroup devices
 */
int
libwacom_has_touch(const WacomDevice *device);

/**
 * Tablet buttons are numbered 'A' through to 'A' + number of buttons.
 *
 * @param device The tablet to query
 * @return The number of buttons on the tablet
 *
 * @ingroup devices
 */
int
libwacom_get_num_buttons(const WacomDevice *device);

/**
 * Tablet keys indices are numbered from zero
 *
 * @param device The tablet to query
 * @return The number of keys on the tablet
 *
 * @ingroup devices
 */
int
libwacom_get_num_keys(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @param num_styli Return location for the number of listed styli
 * @return an array of Styli IDs supported by the device
 *
 * @ingroup styli
 * @deprecated 2.14 Use libwacom_get_styli() instead.
 */
LIBWACOM_DEPRECATED
const int *
libwacom_get_supported_styli(const WacomDevice *device,
			     int *num_styli);

/**
 * @param device The tablet to query
 * @param[out] num_styli Optional return location for the number of listed styli,
 *			 excluding the NULL terminator.
 * @return A null-terminated array of WacomStylus that are supported by this
 *	   device
 *
 * The content of the list is owned by the database and must not be
 * modified or freed. Use free() to free the list.
 *
 * @since 2.14
 * @ingroup styli
 */
const WacomStylus **
libwacom_get_styli(const WacomDevice *device,
		   int *num_styli);

/**
 * @param device The tablet to query
 * @return non-zero if the device has a touch ring or zero otherwise
 *
 * @deprecated 2.12 Use libwacom_get_num_rings() instead.
 * @ingroup devices
 */
int
libwacom_has_ring(const WacomDevice *device) LIBWACOM_DEPRECATED;

/**
 * @param device The tablet to query
 * @return non-zero if the device has a second touch ring or zero otherwise
 *
 * @deprecated 2.12 Use libwacom_get_num_rings() instead.
 * @ingroup devices
 */
int
libwacom_has_ring2(const WacomDevice *device) LIBWACOM_DEPRECATED;

/**
 * @param device The tablet to query
 * @return the number of touch rings on the tablet
 * otherwise
 *
 * @since 2.12
 * @ingroup devices
 */
int
libwacom_get_num_rings(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return non-zero if the device has a touch switch or zero otherwise
 *
 * @ingroup devices
 */
int
libwacom_has_touchswitch(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return the number of modes for the touchring if it has a mode switch
 *
 * @ingroup devices
 */
int
libwacom_get_ring_num_modes(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return the number of modes for the second touchring if it has a mode switch
 *
 * @ingroup devices
 */
int
libwacom_get_ring2_num_modes(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return the number of touch strips on the tablet
 * otherwise
 *
 * @ingroup devices
 */
int
libwacom_get_num_strips(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return the number of modes for each of the touchstrips if any
 *
 * @ingroup devices
 */
int
libwacom_get_strips_num_modes(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return the number of rotary dials on the tablet
 * otherwise
 *
 * @ingroup devices
 */
int
libwacom_get_num_dials(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return the number of modes for the dial, if any
 *
 * @ingroup devices
 */
int
libwacom_get_dial_num_modes(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return the number of modes for the second dial, if any
 *
 * @ingroup devices
 */
int
libwacom_get_dial2_num_modes(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @param num_leds Return location for the number of supported status LEDs
 * @return an array of status LEDs supported by the device
 *
 * @ingroup devices
 */
const WacomStatusLEDs *
libwacom_get_status_leds(const WacomDevice *device,
			 int *num_leds);

/**
 * @param device The tablet to query
 * @param button The ID of the button to check for, between 'A' and 'Z'
 * @return the status LED group id to use
 * or -1 if no LED is available for the given tablet / button
 *
 * @ingroup devices
 */
int
libwacom_get_button_led_group(const WacomDevice *device,
			      char button);

/**
 * @param device The tablet to query
 * @return non-zero if the device is built into the screen (ie a screen tablet)
 * or zero if the device is an external tablet
 * @deprecated 0.7 Use libwacom_get_integration_flags() instead.
 *
 * @ingroup devices
 */
int
libwacom_is_builtin(const WacomDevice *device) LIBWACOM_DEPRECATED;

/**
 * @param device The tablet to query
 * @return non-zero if the device can be used left-handed
 * (rotated 180 degrees)
 *
 * @ingroup devices
 */
int
libwacom_is_reversible(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return the integration flags for the device
 *
 * @ingroup devices
 */
WacomIntegrationFlags
libwacom_get_integration_flags(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @return The bustype of this device.
 *
 * @ingroup devices
 */
WacomBusType
libwacom_get_bustype(const WacomDevice *device);

/**
 * @param device The tablet to query
 * @param button The ID of the button to check for, between 'A' and 'Z'
 * @return a WacomButtonFlags with information about the button
 *
 * @ingroup devices
 */
WacomButtonFlags
libwacom_get_button_flag(const WacomDevice *device,
			 char button);

/**
 * @param device The tablet to query
 * @param button The ID of the button to check for, between 'A' and 'Z'
 * @return The evdev event code sent when the button is pressed or 0 if
 * unknown.
 *
 * @ingroup devices
 */
int
libwacom_get_button_evdev_code(const WacomDevice *device,
			       char button);

/**
 * @param device The tablet to query
 * @param button The ID of the button to check for, between 'A' and 'Z'
 *
 * This function may only be called for buttons with one of the
 * @ref WACOM_BUTTON_MODESWITCH flags set. For all other buttons, it returns
 * @ref WACOM_MODE_SWITCH_NEXT.
 *
 * @return the target mode for this button. Values zero and above signal the
 * number of the target mode, negative values are enumerated in the @WacomModeSwitch
 * enum.
 *
 * @ingroup devices
 * @since 2.15
 */
WacomModeSwitch
libwacom_get_button_modeswitch_mode(const WacomDevice *device,
				    char button);

/**
 * Get the WacomStylus for the given tool ID.
 *
 * The vendor ID is assumed to be the Wacom vendor id 0x56a.
 *
 * @param db A Tablet and Stylus database.
 * @param id The Tool ID for this stylus
 * @return A WacomStylus representing the stylus. Do not free.
 *
 * @ingroup styli
 * @deprecated 2.14 Use libwacom_get_styli() and
 * libwacom_stylus_get_paired_styli() to obtain the WacomStylus directly
 */
LIBWACOM_DEPRECATED
const WacomStylus *
libwacom_stylus_get_for_id(const WacomDeviceDatabase *db,
			   int id);

/**
 * @param stylus The stylus to query
 * @return the ID of the tool
 *
 * @ingroup styli
 */
int
libwacom_stylus_get_id(const WacomStylus *stylus);

/**
 * @param stylus The stylus to query
 * @return the vendor ID of the tool
 *
 * @ingroup styli
 * @since 2.14
 */
int
libwacom_stylus_get_vendor_id(const WacomStylus *stylus);

/**
 * @param stylus The stylus to query
 * @return The name of the stylus
 *
 * @ingroup styli
 */
const char *
libwacom_stylus_get_name(const WacomStylus *stylus);

/**
 * @param stylus The stylus to query
 * @param num_paired_ids The length of the returned list
 * @return The list of other IDs paired to this stylus
 *
 * For historical reasons this function will only return paired ids that
 * match Wacom's vendor ID 0x56a. Callers should use
 * libwacom_stylus_get_paired_styli() instead.
 *
 * @ingroup styli
 * @deprecated 2.14 Use libwacom_stylus_get_paired_styli() instead
 */
LIBWACOM_DEPRECATED
const int *
libwacom_stylus_get_paired_ids(const WacomStylus *stylus,
			       int *num_paired_ids);

/**
 * @param stylus The stylus to query
 * @param[out] num_paired Optional return location for the length of the
 * returned list, excluding the NULL terminator
 * @return A NULL-terminated list contain the styli paired with this stylus
 *
 * The content of the list is owned by the database and must not be
 * modified or freed. Use free() to free the list.
 *
 * @ingroup styli
 * @since 2.14
 */
const WacomStylus **
libwacom_stylus_get_paired_styli(const WacomStylus *stylus,
				 int *num_paired);

/**
 * @param stylus The stylus to query
 * @return The number of buttons on the stylus
 *
 * @ingroup styli
 */
int
libwacom_stylus_get_num_buttons(const WacomStylus *stylus);

/**
 * Check if the given stylus is paired with a separate eraser.
 *
 * If this function returns @c true then the tool described by the given
 * WacomStylus is paired with a separate eraser tool. The actual eraser
 * tool may be located by iterating over the list of paired styli.
 *
 * @param stylus The stylus to query
 * @return Whether the stylus is paired with an eraser
 * @see libwacom_stylus_get_paired_ids
 * @see libwacom_stylus_is_eraser
 *
 * @ingroup styli
 */
int
libwacom_stylus_has_eraser(const WacomStylus *stylus);

/**
 * Check if the given stylus may act like an eraser.
 *
 * If this function returns @c true then the tool described by the given
 * WacomStylus may act like an eraser. Such a tool may be dedicated to
 * sending just eraser events (and paired with a separate tool for "tip"
 * events) or capable of sending both both tip and eraser events.
 *
 * @param stylus The stylus to query
 * @return Whether the stylus can act as an eraser
 * @see libwacom_stylus_get_eraser_type
 * @see libwacom_stylus_has_eraser
 *
 * @ingroup styli
 */
int
libwacom_stylus_is_eraser(const WacomStylus *stylus);

/**
 * Check if the given stylus is a generic stylus.
 *
 * Generic styli are styli that cannot be uniquely identified by their
 * tool ID. Instead a tool ID is assigned by libwacom but these styli
 * cannot be differentiated at runtime. A device may support multiple
 * generic styli but there is no information which stylus is in use
 * at any time.
 *
 * @param stylus The stylus to query
 * @return Non-zero if the stylus is a generic stylus, zero otherwise
 *
 * @since 2.18
 * @ingroup styli
 */
int
libwacom_stylus_is_generic(const WacomStylus *stylus);

/**
 * @param stylus The stylus to query
 * @return Whether the stylus has a lens
 *
 * @ingroup styli
 */
int
libwacom_stylus_has_lens(const WacomStylus *stylus);

/**
 * @param stylus The stylus to query
 * @return Whether the stylus has a relative mouse wheel
 *
 * @ingroup styli
 */
int
libwacom_stylus_has_wheel(const WacomStylus *stylus);

/**
 * @param stylus The stylus to query
 * @return The flags specifying the list of absolute axes
 *
 * @ingroup styli
 */
WacomAxisTypeFlags
libwacom_stylus_get_axes(const WacomStylus *stylus);

/**
 * @param stylus The stylus to query
 * @return The type of stylus
 *
 * @ingroup styli
 */
WacomStylusType
libwacom_stylus_get_type(const WacomStylus *stylus);

/**
 * @param stylus The stylus to query
 * @return The type of eraser on the stylus
 *
 * @ingroup styli
 */
WacomEraserType
libwacom_stylus_get_eraser_type(const WacomStylus *stylus);

/**
 * Print the description of this stylus to the given file.
 *
 * @param fd The file descriptor
 * @param stylus The stylus to print the description for.
 *
 * @ingroup styli
 */
void
libwacom_print_stylus_description(int fd,
				  const WacomStylus *stylus);

/** @addtogroup devices
 * @{ */
const char *
libwacom_match_get_name(const WacomMatch *match);
const char *
libwacom_match_get_uniq(const WacomMatch *match);
WacomBusType
libwacom_match_get_bustype(const WacomMatch *match);
uint32_t
libwacom_match_get_product_id(const WacomMatch *match);
uint32_t
libwacom_match_get_vendor_id(const WacomMatch *match);
const char *
libwacom_match_get_match_string(const WacomMatch *match);
/** @} */

/**
 * Create a new builder to be used into libwacom_new_from_builder().
 * The returned builder must be freed with libwacom_builder_destroy().
 */
WacomBuilder *
libwacom_builder_new(void);
void
libwacom_builder_destroy(WacomBuilder *builder);

/**
 * Change the bustype to the given bustype, overriding the currently set one (if any).
 */
void
libwacom_builder_set_bustype(WacomBuilder *builder,
			     WacomBusType bustype);

/**
 * Change the vendor and product id to the given ids, overriding the currently set ones
 * (if any).
 */
void
libwacom_builder_set_usbid(WacomBuilder *builder,
			   int vendor_id,
			   int product_id);

/**
 * Change the device name to the given name, overriding the currently set one (if any).
 *
 * The device name is the name set in the libwacom database and may not match the
 * kernel name for this device. See libwacom_builder_set_match_name() to set the kernel
 * name.
 */
void
libwacom_builder_set_device_name(WacomBuilder *builder,
				 const char *name);

/**
 * Change the match name to the given name, overriding the currently set one (if any).
 *
 * The match name is the device name advertised by the kernel and may be different
 * to the device name, the human-readable name as set in the libwacom database.
 */
void
libwacom_builder_set_match_name(WacomBuilder *builder,
				const char *name);

/**
 * Change the uniq to the given uniq, overriding the currently set one (if any).
 */
void
libwacom_builder_set_uniq(WacomBuilder *builder,
			  const char *uniq);

/** @cond hide_from_doxygen */
#endif /* _LIBWACOM_H_ */
/** @endcond */

/* vim: set noexpandtab tabstop=8 shiftwidth=8: */
