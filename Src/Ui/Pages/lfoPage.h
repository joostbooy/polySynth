#ifndef LfoPage_h
#define LfoPage_h

#include "lfo.h"
#include "lfoList.h"
#include "listPage.h"

namespace LfoPage {

  using TopPage::canvas_;
  using TopPage::engine_;
  using TopPage::settings_;
  using TopPage::ui_;

  bool pasteable_;
  Lfo lfo_;
  LfoList lfoList_;

  float speed = 1.f;
  const int w = 100;

  void clear() {
    settings_->selectedLfo().init();
    ui_->resetAllPots();
  }

  void randomise() {
    settings_->selectedLfo().randomise();
    ui_->resetAllPots();
  }

  void copy() {
    lfo_.paste(&settings_->selectedLfo());
    pasteable_ = true;
  }

  bool paste() {
    if (pasteable_) {
      settings_->selectedLfo().paste(&lfo_);
      ui_->resetAllPots();
      return true;
    }
    return false;
  }

  void resyncAll() {
    engine_->addReqestBlocking(Engine::START);
    MessagePainter::show("LFO'S RESYNCED");
  }

  void init() {
    pasteable_ = false;
    lfo_.init();
    lfoList_.init(engine_, settings_, ui_);

    // find best increment value for lfo drawing
    float value = 1.f;
    float targetInc = 1.f / w;
    size_t size = LookupTablesUtils::size(lut_phase_inc);

    for (size_t i = 0; i < size; i++) {
      float currentValue = SettingsUtils::difference(lut_phase_inc[i], targetInc);
      if (currentValue < value) {
        value = currentValue;
        speed = (1.f / size) * i;
      }
    }
  }

  void enter() {
    ListPage::setList(&lfoList_);
    ListPage::setClearCallback(&clear);
    ListPage::setCopyCallback(&copy);
    ListPage::setPasteCallback(&paste);
    ListPage::setRandomiseCallback(&randomise);
    ListPage::setFooterCallback(&resyncAll);
    ListPage::setFooterText("RESYNC");
    ListPage::enter();
  }

  void exit() {
    ListPage::exit();
  }

  void onButton(int id, int state) {
    ListPage::onButton(id, state);
  }

  void onEncoder(int id, int state) {
    ListPage::onEncoder(id, state);
  }

  void refreshLeds() {
    ListPage::refreshLeds();
  }

  void draw() {
    ListPage::draw();

    Lfo lfo;
    LfoEngine lfoEngine;

    lfo.paste(&settings_->selectedLfo());
    lfo.setPhaseOffsetSpread(0.f);
    lfo.setSkewSpread(0.f);
    lfo.setClockSync(false);
    lfo.setRandomMax(false);
    lfo.setDelay(1.f);
    lfo.setSpeed(speed);  
    lfoEngine.init(&lfo);

    const int x = 128;
    const int y = 12;
    const int h = 30;

    int lastX;
    int lastY;

    // draw wave
    for (int x2 = 0; x2 < w; ++x2) {
      int x_ = x + x2;
      int y_ = y + (h * (1.f - lfoEngine.next()));
      if (x2 > 0) {
        canvas_->drawLine(lastX, lastY, x_, y_, Canvas::BLACK);
      }
      lastX = x_;
      lastY = y_;
    }

    // draw phase
    Canvas::Color color;
    int index = settings_->lfoIndex();

    for (size_t i = 0; i < Settings::kNumVoices; i++) {
      float phase = engine_->voiceEngine().voice(i).lfoEngine(index).phase();
      if (i == engine_->voiceEngine().mostRecentVoice().index()) {
        color = Canvas::BLACK;
      } else {
        color = Canvas::GRAY;
      }
      canvas_->verticalLine(x + (phase * w), y, h, color);
    }
  }

  const size_t targetFps() {
    return 32;
  }

  Pages::Page page = {
      &init,
      &enter,
      &exit,
      &draw,
      &refreshLeds,
      &onButton,
      &onEncoder,
      &targetFps,
  };

};  // namespace LfoPage

#endif
