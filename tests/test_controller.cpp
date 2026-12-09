#include "session_controller.hpp"
#include "test_util.hpp"

#include <QtCore/QCoreApplication>
#include <QtTest/QSignalSpy>
#include <QtTest/QTest>
#include <qtestsupport_core.h>

using memore::app::SessionController;

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    SessionController ctrl;
    QSignalSpy stateSpy(&ctrl, &SessionController::stateChanged);
    QSignalSpy trialSpy(&ctrl, &SessionController::trialChanged);
    QSignalSpy respSpy(&ctrl, &SessionController::responseChanged);
    QSignalSpy audioSpy(&ctrl, &SessionController::audioConfigChanged);

    CHECK(!ctrl.running());
    CHECK(!ctrl.paused());
    CHECK(!ctrl.completed());
    CHECK(!ctrl.stimVisible());
    CHECK(ctrl.nLevel() == 2);
    CHECK(ctrl.trialIndex() == 0);
    CHECK(ctrl.totalTrials() == 0);
    CHECK(ctrl.activePos() == -1);
    CHECK(ctrl.activeAudio() == -1);
    CHECK(!ctrl.posPressed());
    CHECK(!ctrl.audioPressed());
    CHECK(ctrl.streak() == 0);
    CHECK(!ctrl.muted());
    CHECK(!ctrl.showAudioText());
    CHECK(ctrl.verdictText().isEmpty());

    ctrl.setNLevel(0);
    CHECK(ctrl.nLevel() == 1);
    CHECK(stateSpy.count() == 1);

    ctrl.setNLevel(1);
    CHECK(stateSpy.count() == 1);

    ctrl.setNLevel(99);
    CHECK(ctrl.nLevel() == 12);
    CHECK(stateSpy.count() == 2);

    ctrl.setNLevel(2);
    CHECK(ctrl.nLevel() == 2);

    ctrl.setMuted(true);
    CHECK(ctrl.muted());
    CHECK(audioSpy.count() == 1);

    ctrl.setMuted(true);
    CHECK(audioSpy.count() == 1);

    ctrl.setShowAudioText(true);
    CHECK(ctrl.showAudioText());
    CHECK(audioSpy.count() == 2);

    ctrl.setShowAudioText(true);
    CHECK(audioSpy.count() == 2);

    ctrl.startSession();
    CHECK(ctrl.running());
    CHECK(!ctrl.paused());
    CHECK(!ctrl.completed());
    CHECK(ctrl.stimVisible());
    CHECK(ctrl.trialIndex() == 1);
    CHECK(ctrl.totalTrials() == 22);
    CHECK(ctrl.activePos() >= 0 && ctrl.activePos() < 8);
    CHECK(ctrl.activeAudio() >= 0 && ctrl.activeAudio() < 8);

    ctrl.setNLevel(5);
    CHECK(ctrl.nLevel() == 2);

    const int warmupResp = respSpy.count();
    ctrl.respondPosition();
    ctrl.respondAudio();
    CHECK(!ctrl.posPressed());
    CHECK(!ctrl.audioPressed());
    CHECK(respSpy.count() == warmupResp);

    ctrl.togglePause();
    CHECK(!ctrl.running());
    CHECK(ctrl.paused());
    CHECK(!ctrl.stimVisible());
    CHECK(ctrl.activePos() == -1);
    CHECK(ctrl.activeAudio() == -1);

    ctrl.setNLevel(4);
    CHECK(ctrl.nLevel() == 2);

    ctrl.togglePause();
    CHECK(ctrl.running());
    CHECK(!ctrl.paused());
    CHECK(ctrl.stimVisible());
    CHECK(ctrl.trialIndex() == 1);

    QTest::qWait(650);
    CHECK(ctrl.running());
    CHECK(!ctrl.stimVisible());
    CHECK(ctrl.trialIndex() == 1);
    CHECK(ctrl.activePos() == -1);
    CHECK(ctrl.activeAudio() == -1);

    ctrl.stopSession();
    CHECK(!ctrl.running());
    CHECK(!ctrl.paused());
    CHECK(!ctrl.completed());
    CHECK(!ctrl.stimVisible());
    CHECK(ctrl.trialIndex() == 0);
    CHECK(ctrl.totalTrials() == 0);
    CHECK(!ctrl.posPressed());
    CHECK(!ctrl.audioPressed());
    CHECK(trialSpy.count() > 0);

    ctrl.setNLevel(1);
    ctrl.startSession();
    CHECK(ctrl.trialIndex() == 1);
    CHECK(ctrl.totalTrials() == 21);

    for (int elapsed = 0; elapsed < 4000 && ctrl.trialIndex() < 2; elapsed += 50)
        QTest::qWait(50);
    CHECK(ctrl.trialIndex() == 2);

    const int respBefore = respSpy.count();
    ctrl.respondPosition();
    CHECK(ctrl.posPressed());
    CHECK(!ctrl.audioPressed());
    CHECK(respSpy.count() == respBefore + 1);

    ctrl.respondPosition();
    CHECK(respSpy.count() == respBefore + 1);

    ctrl.respondAudio();
    CHECK(ctrl.audioPressed());
    CHECK(respSpy.count() == respBefore + 2);

    ctrl.stopSession();
    return 0;
}
