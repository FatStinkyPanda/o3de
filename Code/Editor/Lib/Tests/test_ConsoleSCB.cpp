/*
 * Copyright (c) Contributors to the Open 3D Engine Project.
 * For complete copyright and license terms please see the LICENSE at the root of this distribution.
 *
 * SPDX-License-Identifier: Apache-2.0 OR MIT
 *
 */

#include "EditorDefs.h"
#include <AzTest/AzTest.h>
#include <AzCore/UnitTest/TestTypes.h>

#include "IEditorMock.h"
#include <Controls/ConsoleSCB.h>

#include <QCoreApplication>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QScrollBar>
#include <QTextBlock>
#include <QTextCursor>
#include <QTextDocument>

#include <memory>
#include <vector>

namespace ConsoleSCBUnitTests
{
    // One run of text in the console with the format the console gave it.
    struct Fragment
    {
        int m_block = 0;
        QString m_text;
        QRgb m_foreground = 0;
        int m_fontWeight = 0;

        bool operator==(const Fragment& other) const
        {
            return m_block == other.m_block && m_text == other.m_text && m_foreground == other.m_foreground &&
                m_fontWeight == other.m_fontWeight;
        }
    };

    // Everything the console shows: its text with formats, cursor and scroll state.
    struct ConsoleState
    {
        std::vector<Fragment> m_fragments;
        QString m_plainText;
        int m_cursorPosition = 0;
        int m_cursorAnchor = 0;
        int m_scrollValue = 0;
        int m_scrollMaximum = 0;
    };

    class ConsoleSCBTest : public ::UnitTest::LeakDetectionFixture
    {
    protected:
        void SetUp() override
        {
            SetIEditor(&m_editorMock);
            m_clearConsoleOnGameModeStart = gSettings.clearConsoleOnGameModeStart;
        }

        void TearDown() override
        {
            gSettings.clearConsoleOnGameModeStart = m_clearConsoleOnGameModeStart;
            SetIEditor(nullptr);
        }

        static QPlainTextEdit* TextEdit(CConsoleSCB& console)
        {
            return console.findChild<QPlainTextEdit*>("textEdit");
        }

        static ConsoleState State(CConsoleSCB& console)
        {
            QPlainTextEdit* textEdit = TextEdit(console);
            ConsoleState state;
            int blockNumber = 0;
            for (QTextBlock block = textEdit->document()->begin(); block.isValid(); block = block.next(), ++blockNumber)
            {
                for (auto fragmentIt = block.begin(); !fragmentIt.atEnd(); ++fragmentIt)
                {
                    const QTextFragment fragment = fragmentIt.fragment();
                    const QTextCharFormat format = fragment.charFormat();
                    state.m_fragments.push_back(
                        { blockNumber, fragment.text(), format.foreground().color().rgba(), format.fontWeight() });
                }
            }
            state.m_plainText = textEdit->toPlainText();
            state.m_cursorPosition = textEdit->textCursor().position();
            state.m_cursorAnchor = textEdit->textCursor().anchor();
            state.m_scrollValue = textEdit->verticalScrollBar()->value();
            state.m_scrollMaximum = textEdit->verticalScrollBar()->maximum();
            return state;
        }

        static void ExpectSameState(CConsoleSCB& expected, CConsoleSCB& actual)
        {
            const ConsoleState expectedState = State(expected);
            const ConsoleState actualState = State(actual);
            EXPECT_EQ(expectedState.m_plainText, actualState.m_plainText);
            ASSERT_EQ(expectedState.m_fragments.size(), actualState.m_fragments.size());
            for (size_t i = 0; i < expectedState.m_fragments.size(); ++i)
            {
                EXPECT_TRUE(expectedState.m_fragments[i] == actualState.m_fragments[i]) << "fragment " << i;
            }
            EXPECT_EQ(expectedState.m_cursorPosition, actualState.m_cursorPosition);
            EXPECT_EQ(expectedState.m_cursorAnchor, actualState.m_cursorAnchor);
            EXPECT_EQ(expectedState.m_scrollValue, actualState.m_scrollValue);
            EXPECT_EQ(expectedState.m_scrollMaximum, actualState.m_scrollMaximum);
        }

        // How the console drew every line before lines were drawn together: each line at once.
        static void AddAndDraw(CConsoleSCB& console, const QString& text, bool newLine)
        {
            console.AddToConsole(text, newLine);
            console.FlushText();
        }

        static void RunEventLoopTurn()
        {
            QCoreApplication::processEvents();
        }

        // Lines with every color code, bold colors, lines without a new line, carriage returns, empty lines and
        // dollar signs that are not color codes.
        static std::vector<std::pair<QString, bool>> MixedLines()
        {
            std::vector<std::pair<QString, bool>> lines;
            for (int i = 0; i < 300; ++i)
            {
                QString text;
                switch (i % 8)
                {
                case 0: text = QString("plain line %1").arg(i); break;
                case 1: text = QString("$4error line %1").arg(i); break;
                case 2: text = QString("$6warning line %1   ").arg(i); break;
                case 3: text = QString("$%1color %2").arg(i % 10).arg(i); break;
                case 4: text = QString("carriage\r\nreturn %1").arg(i); break;
                case 5: text = QString(); break;
                case 6: text = QString("costs $x and ends with $"); break;
                default: text = QString(" continued %1").arg(i); break;
                }
                lines.emplace_back(text, i % 7 != 6);
            }
            return lines;
        }

        ::testing::NiceMock<CEditorMock> m_editorMock;
        bool m_clearConsoleOnGameModeStart = false;
    };

    TEST_F(ConsoleSCBTest, AddToConsole_LinesDrawnOnTheNextEventLoopTurn_SameConsoleAsDrawingEachLine)
    {
        auto expected = std::make_unique<CConsoleSCB>();
        auto actual = std::make_unique<CConsoleSCB>();
        RunEventLoopTurn();

        for (const auto& [text, newLine] : MixedLines())
        {
            AddAndDraw(*expected, text, newLine);
            actual->AddToConsole(text, newLine);
        }
        RunEventLoopTurn();

        ExpectSameState(*expected, *actual);
        EXPECT_FALSE(State(*actual).m_plainText.isEmpty());
    }

    TEST_F(ConsoleSCBTest, AddToConsole_LinesWrittenAcrossSeveralTurns_SameConsoleAsDrawingEachLine)
    {
        auto expected = std::make_unique<CConsoleSCB>();
        auto actual = std::make_unique<CConsoleSCB>();
        RunEventLoopTurn();

        int count = 0;
        for (const auto& [text, newLine] : MixedLines())
        {
            AddAndDraw(*expected, text, newLine);
            actual->AddToConsole(text, newLine);
            if (++count % 37 == 0)
            {
                RunEventLoopTurn();
            }
        }
        RunEventLoopTurn();

        ExpectSameState(*expected, *actual);
    }

    TEST_F(ConsoleSCBTest, AddToConsole_LongRunsOfOneColor_SameConsoleAsDrawingEachLine)
    {
        auto expected = std::make_unique<CConsoleSCB>();
        auto actual = std::make_unique<CConsoleSCB>();
        RunEventLoopTurn();

        std::vector<std::pair<QString, bool>> lines;
        for (int i = 0; i < 2000; ++i)
        {
            // a flood of one warning, some continued on the same line, some empty, with a change of color now and then
            const int color = (i / 500) % 2 == 0 ? 6 : 1;
            lines.emplace_back(i % 97 == 0 ? QString() : QString("$%1warning %2  ").arg(color).arg(i), i % 13 != 0);
            if (i % 250 == 249)
            {
                lines.emplace_back(QString("plain %1").arg(i), true);
            }
        }
        for (const auto& [text, newLine] : lines)
        {
            AddAndDraw(*expected, text, newLine);
            actual->AddToConsole(text, newLine);
        }
        RunEventLoopTurn();

        ExpectSameState(*expected, *actual);
    }

    TEST_F(ConsoleSCBTest, Construct_LinesWrittenBeforeTheConsoleExisted_DrawnWithTheirColors)
    {
        CConsoleSCB::AddToPendingLines("$4startup error", true);
        CConsoleSCB::AddToPendingLines("startup line", true);
        auto console = std::make_unique<CConsoleSCB>();

        QPlainTextEdit* textEdit = TextEdit(*console);
        const QTextCursor found = textEdit->document()->find("startup error");
        ASSERT_FALSE(found.isNull());
        const QTextCursor plain = textEdit->document()->find("startup line");
        ASSERT_FALSE(plain.isNull());
        // An error line keeps its own color, which is not the color of plain text.
        EXPECT_NE(found.charFormat().foreground().color().rgba(), plain.charFormat().foreground().color().rgba());
        EXPECT_LT(found.position(), plain.position());
    }

    TEST_F(ConsoleSCBTest, RefreshStyle_LinesNotYetDrawn_KeptInOrderBeforeTheStyleChange)
    {
        auto expected = std::make_unique<CConsoleSCB>();
        auto actual = std::make_unique<CConsoleSCB>();
        RunEventLoopTurn();

        AddAndDraw(*expected, "$4first line", true);
        actual->AddToConsole("$4first line", true);
        RunEventLoopTurn();

        AddAndDraw(*expected, "$6second line", true);
        actual->AddToConsole("$6second line", true);
        expected->RefreshStyle();
        actual->RefreshStyle(); // the second line has not been drawn yet

        AddAndDraw(*expected, "$4third line", true);
        actual->AddToConsole("$4third line", true);
        RunEventLoopTurn();

        ExpectSameState(*expected, *actual);
        const QString text = State(*actual).m_plainText;
        EXPECT_LT(text.indexOf("first line"), text.indexOf("second line"));
        EXPECT_LT(text.indexOf("second line"), text.indexOf("third line"));
    }

    TEST_F(ConsoleSCBTest, BeginGameMode_ClearOnPlay_LinesNotYetDrawnAreClearedToo)
    {
        gSettings.clearConsoleOnGameModeStart = true;
        auto expected = std::make_unique<CConsoleSCB>();
        auto actual = std::make_unique<CConsoleSCB>();
        RunEventLoopTurn();

        AddAndDraw(*expected, "before game mode", true);
        actual->AddToConsole("before game mode", true);
        static_cast<IEditorNotifyListener*>(expected.get())->OnEditorNotifyEvent(eNotify_OnBeginGameMode);
        static_cast<IEditorNotifyListener*>(actual.get())->OnEditorNotifyEvent(eNotify_OnBeginGameMode);

        AddAndDraw(*expected, "in game mode", true);
        actual->AddToConsole("in game mode", true);
        RunEventLoopTurn();

        ExpectSameState(*expected, *actual);
        EXPECT_EQ(-1, State(*actual).m_plainText.indexOf("before game mode"));
        EXPECT_NE(-1, State(*actual).m_plainText.indexOf("in game mode"));
    }

    TEST_F(ConsoleSCBTest, FindNext_LineNotYetDrawn_IsFound)
    {
        auto console = std::make_unique<CConsoleSCB>();
        RunEventLoopTurn();

        console->AddToConsole("a line to find later", true);
        QLineEdit* lineEditFind = console->findChild<QLineEdit*>("lineEditFind");
        ASSERT_NE(nullptr, lineEditFind);
        lineEditFind->setText("to find");
        Q_EMIT lineEditFind->returnPressed(); // runs findNext before the event loop turns

        EXPECT_EQ(QString("to find"), TextEdit(*console)->textCursor().selectedText());
    }
} // namespace ConsoleSCBUnitTests
