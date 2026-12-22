// SPDX-FileCopyrightText: 2026 airplay-esp32 contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "esp_err.h"
#include <stdbool.h>

/**
 * USB Audio Class sink — the board enumerates as a USB speaker and plays
 * the host's audio through the same I2S DAC path AirPlay uses.
 */

/**
 * Called when the sink takes the output (`true`) and gives it up (`false`).
 *
 * AirPlay and the USB sink cannot both drive I2S, so the owner of the
 * callback is expected to stop AirPlay's playback task on `true` and start it
 * again on `false`.  Invoked from the sink's writer task, so it may block.
 */
typedef void (*usb_audio_sink_state_cb_t)(bool streaming);

/**
 * Start the UAC device and the writer task that drains it into the DAC.
 */
esp_err_t usb_audio_sink_init(usb_audio_sink_state_cb_t state_cb);

/**
 * True while the sink holds the output, i.e. the host is streaming.
 */
bool usb_audio_sink_is_streaming(void);

/**
 * Allow or forbid the sink from driving the output.
 *
 * While forbidden the host's packets are read and discarded.  Forbidding
 * while the sink holds the output makes it release the output and call the
 * state callback with `false`; this function returns once that has happened
 * (or after about a second), so the caller may take I2S straight away.
 * Starts allowed.
 */
void usb_audio_sink_set_output_allowed(bool allowed);
