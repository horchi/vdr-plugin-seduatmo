/*
 * seduthred.c: A plugin for the Video Disk Recorder
 *
 * See the README file for copyright information and how to reach the author.
 *
 * $Id: config.c,v 1.27 2012/11/28 06:29:24 wendel Exp $
 */

#include <string.h>

#include "config.h"
#include "common.h"

//***************************************************************************
// Global Configuration
//***************************************************************************

cSeduConfig cfg;

//***************************************************************************
// cConfigData
//***************************************************************************

cSeduConfig::cSeduConfig()
{
   strcpy(seduRGBOrder, "BGR");
}

cSeduConfig::cSeduConfig(const cSeduConfig& other)
{
   *this = other;
}

cSeduConfig::~cSeduConfig()
{
   free(tvIp);
   free(grabPlugin);
   delete[] leds;
}

cSeduConfig& cSeduConfig::operator=(const cSeduConfig& other)
{
   if (this == &other)
      return *this;

   grabWidth = other.grabWidth;
   grabHeight = other.grabHeight;

   threshold = other.threshold;
   adjGreen = other.adjGreen;
   adjRed = other.adjRed;
   adjBlue = other.adjBlue;
   frequence = other.frequence;
   average = other.average;
   gamma = other.gamma;
   xDeep = other.xDeep;
   yDeep = other.yDeep;
   black = other.black;

   viewMode = other.viewMode;
   fixedR = other.fixedR;
   fixedG = other.fixedG;
   fixedB = other.fixedB;
   effectSpeed = other.effectSpeed;

   showMainmenu = other.showMainmenu;
   memcpy(seduRGBOrder, other.seduRGBOrder, sizeof(seduRGBOrder));
   seduMode = other.seduMode;
   detectCineBars = other.detectCineBars;

   free(tvIp);
   tvIp = other.tvIp ? strdup(other.tvIp) : nullptr;

   free(grabPlugin);
   grabPlugin = other.grabPlugin ? strdup(other.grabPlugin) : nullptr;

   loglevel = other.loglevel;

   delete[] leds;
   leds = nullptr;
   ledCount = other.ledCount;

   if (other.leds && ledCount > 0)
   {
      leds = new cLed[ledCount]();

      for (size_t i = 0; i < ledCount; i++)
         leds[i] = other.leds[i];
   }

   return *this;
}

//***************************************************************************
// Create Leds from config
//***************************************************************************

cSeduConfig::cLed* cSeduConfig::createLeds(cLedConfs* conf)
{
   int seq = 0;
   delete[] leds;

   grabWidth = 0;
   grabHeight = 0;

   ledCount = conf->Count();
   leds = new cLed[ledCount]();

   for (cLedConf* l = conf->First(); l; l = conf->Next(l))
   {
      tell(1, "led%d (%d) %d/%d  %d/%d", seq, l->Pos(),
           l->X(), l->Y(),
           l->ToX(), l->ToY());

      if (l->isValid())
      {
         // calc size of led matrix

         if (grabWidth < l->X())
            grabWidth = l->X();
         if (grabWidth < l->ToX())
            grabWidth = l->ToX();
         if (grabHeight < l->Y())
            grabHeight = l->Y();
         if (grabHeight < l->ToY())
            grabHeight = l->ToY();

         leds[seq].lp  = (LedPosition)l->Pos();
         leds[seq].x   = l->X();
         leds[seq].y   = l->Y();
         leds[seq].toX = l->ToX();
         leds[seq].toY = l->ToY();

         strcpy(leds[seq].rgbOrder, l->RgbOrder());

         seq++;
      }
   }

   ledCount = seq;
   grabWidth++;
   grabHeight++;

   return leds;
}
