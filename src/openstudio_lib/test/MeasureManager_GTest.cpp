/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) OpenStudio Coalition and other contributors.
*  See also https://openstudiocoalition.org/about/software_license/
***********************************************************************************************************************/

#include <gtest/gtest.h>

// MeasureManager is defined in shared_gui_components, but this test lives in openstudio_lib/test/
// because it requires the live QApplication that OpenStudioLibFixture provides
#include "OpenStudioLibFixture.hpp"

#include "../../shared_gui_components/MeasureManager.hpp"

#include <QElapsedTimer>
#include <QHostAddress>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTimer>
#include <QUrl>

using namespace openstudio;

namespace {

QUrl localUrl(quint16 port) {
  return {QString("http://127.0.0.1:%1").arg(port)};
}

// Returns a port that nothing is listening on
quint16 freePort() {
  QTcpServer tcpServer;
  tcpServer.listen(QHostAddress::LocalHost);
  const quint16 port = tcpServer.serverPort();
  tcpServer.close();
  return port;
}

}  // namespace

TEST_F(OpenStudioLibFixture, MeasureManager_WaitForStarted_NoServer) {
  MeasureManager measureManager(nullptr);
  measureManager.setUrl(localUrl(freePort()));

  QElapsedTimer timer;
  timer.start();
  EXPECT_FALSE(measureManager.waitForStarted(1000));
  EXPECT_FALSE(measureManager.isStarted());
  // Must honor the time budget: at most one extra per-request timeout (1 s) past it
  EXPECT_LT(timer.elapsed(), 3000);
}

// A server that accepts the TCP connection but never replies: the reply never finishes on its own.
// This is also what happens on macOS 27 with Qt <= 6.10, where a refused connection is reported as connected (#899).
// It used to hang waitForStarted forever
TEST_F(OpenStudioLibFixture, MeasureManager_WaitForStarted_ServerNeverResponds) {
  QTcpServer silentServer;
  ASSERT_TRUE(silentServer.listen(QHostAddress::LocalHost));

  MeasureManager measureManager(nullptr);
  measureManager.setUrl(localUrl(silentServer.serverPort()));

  QElapsedTimer timer;
  timer.start();
  EXPECT_FALSE(measureManager.waitForStarted(2500));
  EXPECT_FALSE(measureManager.isStarted());
  EXPECT_LT(timer.elapsed(), 5000);
}

// The server only starts listening after waitForStarted began polling, like at application startup
TEST_F(OpenStudioLibFixture, MeasureManager_WaitForStarted_ServerStartsLate) {
  const quint16 port = freePort();

  QTcpServer httpServer;
  QObject::connect(&httpServer, &QTcpServer::newConnection, [&httpServer]() {
    while (QTcpSocket* socket = httpServer.nextPendingConnection()) {
      QObject::connect(socket, &QTcpSocket::readyRead, socket, [socket]() {
        socket->readAll();
        socket->write("HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nContent-Length: 2\r\nConnection: close\r\n\r\n{}");
        socket->disconnectFromHost();
      });
      QObject::connect(socket, &QTcpSocket::disconnected, socket, &QObject::deleteLater);
    }
  });
  // waitForStarted processes events on this thread, so the timer fires and the server gets serviced while it polls
  QTimer::singleShot(300, &httpServer, [&httpServer, port]() { ASSERT_TRUE(httpServer.listen(QHostAddress::LocalHost, port)); });

  MeasureManager measureManager(nullptr);
  measureManager.setUrl(localUrl(port));

  QElapsedTimer timer;
  timer.start();
  EXPECT_TRUE(measureManager.waitForStarted(10000));
  EXPECT_TRUE(measureManager.isStarted());
  EXPECT_GE(timer.elapsed(), 250);
  EXPECT_LT(timer.elapsed(), 5000);

  // Once started, it returns immediately
  timer.restart();
  EXPECT_TRUE(measureManager.waitForStarted(10000));
  EXPECT_LT(timer.elapsed(), 100);
}
