/**
 *  osd2web plugin for the Video Disk Recorder
 *
 *  vaapivideo.h
 *
 *  Service interface of the mediaplayer of the vaapivideo output plugin
 *  (https://github.com/dnehring7/vdr-plugin-vaapivideo, version 1.13.0 or newer)
 *
 *  The layout of the struct is the ABI of the service, it is taken over
 *  unchanged from the vaapivideo README ("Mediaplayer remote control").
 *
 * This code is distributed under the terms and conditions of the
 * GNU GENERAL PUBLIC LICENSE. See the file COPYING for details.
 *
 **/

#pragma once

#include <stdint.h>
#include <string.h>

#include <vdr/plugin.h>

#define MEDIAPLAYER_CONTROL_SERVICE "Mediaplayer-Control-v1.0"
#define MEDIAPLAYER_EVENT_SERVICE   "Mediaplayer-Event-v1.0"

//***************************************************************************
// Mediaplayer Service V1
//***************************************************************************

struct MediaplayerServiceV1
{
   enum Command
   {
      cmdStatus = 0                 // only reads the state (allowed in every thread)
   };

   enum Kind
   {
      kindNone    = 0,
      kindVideo   = 1,
      kindAudio   = 2,
      kindPicture = 3
   };

   enum State
   {
      stIdle        = 0,
      stOpening     = 1,
      stPlaying     = 2,
      stPaused      = 3,
      stFastForward = 4,
      stFastRewind  = 5,
      stSlowForward = 6,
      stSlowRewind  = 7
   };

   uint32_t size;               // in and out: sizeof(struct MediaplayerServiceV1)
   // in: every command
   uint32_t command;
   uint32_t onlySession;        // act on this playback only, 0 = any; not for Play
   int32_t  value;              // position, track or entry
   // in: Play
   char     label[256];
   char     returnPlugin[64];
   uint32_t singleFile;
   char     source[4096];       // out: what was started, a URL shortened
   uint32_t startEntry;
   int32_t  startPositionMs;
   // out: errors
   uint32_t entryError;         // why an entry could not be played, 0 = no error
   char     message[256];       // the reason in words (English)
   uint32_t result;             // why the command was refused, 0 = accepted
   // out: playback
   uint32_t allowedCommands;    // bit n set = command n is possible now
   int32_t  endPositionMs;      // where it ended, 0 = its last entry played through
   uint32_t endReason;
   uint32_t session;            // number of the playback, new with every Play
   uint32_t state;
   int32_t  trickSpeed;         // speed step, -1 = no trick mode
   // out: the current entry
   char     album[128];         // songs only
   char     artist[128];        // songs only
   int32_t  durationMs;         // 0 = unknown (live stream, picture)
   uint32_t entry;              // its number, 1 = first
   uint32_t entryCount;         // number of entries in the playlist
   char     entryUri[4096];     // its path or shortened URL
   uint32_t kind;               // 0 = none open, 1 = video, 2 = audio, 3 = picture
   int32_t  positionMs;
   char     title[256];         // "Artist - Title" for a tagged song
   // out: tracks
   int32_t  audioTrack;         // selected one, 0 = first, -1 = none
   uint32_t audioTrackCount;
   int32_t  subtitleTrack;      // selected one, 0 = first, -1 = off
   uint32_t subtitleTrackCount;
   // out: video, all 0 without one
   uint32_t videoHeight;        // in pixels
   uint32_t videoRateMilliHz;   // frame rate in 1/1000 Hz, 0 = unknown
   uint32_t videoWidth;         // in pixels
};

static_assert(sizeof(MediaplayerServiceV1) == 9388, "MediaplayerServiceV1 must match the ABI of vaapivideo");

//***************************************************************************
// Query the current state of the mediaplayer
//   returns true if a mediaplayer playback is running
//***************************************************************************

inline bool getMediaplayerState(MediaplayerServiceV1& state)
{
   memset(&state, 0, sizeof(state));
   state.size = sizeof(state);
   state.command = MediaplayerServiceV1::cmdStatus;

   if (!cPluginManager::CallFirstService(MEDIAPLAYER_CONTROL_SERVICE, &state))
      return false;

   return state.result == 0 && state.state != MediaplayerServiceV1::stIdle;
}
