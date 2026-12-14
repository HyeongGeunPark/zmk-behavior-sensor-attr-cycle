# ZMK Sensor Driver Attribute Cycler

This behaviour cycles through a list of values and sends the selected value to a sensor driver attribute. I made it to cycle through DPI values on the Ploopy mouse, but it may be able to do more than that.

## Fork changes

Forked for a split keyboard whose sensor lives on one half while the keys that
change it live on the other.

- Locality is `BEHAVIOR_LOCALITY_GLOBAL` instead of `BEHAVIOR_LOCALITY_EVENT_SOURCE`,
  so a key on either half reaches the half that owns the sensor.
- `sensor_device` is optional. The same behavior node can then be declared once
  for every part of the split, with only the part holding the sensor naming it;
  the others keep the index in step and do nothing else. Previously the phandle
  was required and builds without the sensor did not link.
- Backwards cycling works. `param1` is unsigned, so a "previous" binding of -1
  arrived as 0xFFFFFFFF and the index only ever moved forwards.
- The central decides the value. It turns the step in the keymap into the
  index to select before the binding runs anywhere, so every part lands on the
  same one. When the step itself was sent, each part applied it to its own
  index, and a part that restarted alone or missed a key press stayed out of
  step for good; now the next key press puts it right. All parts need this
  firmware: an older one reads the index as a number of steps.
- `zmk_behavior_sensor_attr_cycle_value()` in `behavior_sensor_attr_cycle.h`
  returns the selected value, for code elsewhere that has to follow it. On a
  part without the sensor that is what the part last asked for, not a reading
  from the sensor.

## Features

- Can persist values to storage and reload them at startup.
- Can delay loading at start, in case drivers are not ready.
- Can cycles forwards or backwards.

## Configuration

See and example in my [Ploopy mouse keymap](https://github.com/george-norton/zmk-keyboard-ploopy/blob/5f04c84d964a73106ec5563be07f08e38472c015/boards/arm/ploopy_mouse/ploopy_mouse.keymap#L52).

The `attr` value is driver specific, sensor drivers provide a `set_attr` function ([like this](https://github.com/george-norton/zmk-driver-pmw3360/blob/0dfa2f0411b795613a35f222f993e45a1e4cc32a/drivers/input/input_pmw3360.c#L365)), this allows runtime modification of certain attributes. Only things exposed through this API are modifiable by this behavior.

Persisting to flash requires that you have configured your board to work with the settings API. You will need a storage flash partition and a bunch of config options enabled. If your board supports ZMK studio, you probably have all this setup already.

## TODO

- Configurable channels?
- Cycle val2 as well?
