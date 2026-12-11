#include "stdafx.h"
#include "GameScene.hpp"

GameScene :: GameScene(const InitData& init) : IScene{ init }
{
	//Common::SetBackground();

	m_firstIsA = (getData().round % 2 == 1);
}

void GameScene::update()
{
	switch (m_phase)
	{
	case Phase::Wait:
		updateWait();
		break;

	case Phase::Input:
		updateInput();
		break;

	case Phase::Confirm:
		updateConfirm();
		break;

	case Phase::Done:
		updateDone();
		break;
	}
}

void GameScene::draw() const
{
	const double centerX = Scene::Center().x;
	const auto& data = getData();
	//const ColorF playerColor = IsCurrentA() ? Common::ColorA : Common::ColorB;

	//RectF{ 0,0,12,Scene::Height() }.draw(playerColor);
	//RectF{ Scene::Width() - 12,0,12,Scene::Height() }.draw(playerColor);

	//Common::GetSmallFont()(U"第{}問/全{}問"_fmt(data, round, MaxRounds))
		//.drawAt(centerX, 40, Common::SubTextColor);
	//Common::GetMainFont()(U"お題：" + data.selectedTopic)
		//.drawAt(centerX, 85, Common::TextColor);

	drawProgress();

	switch (m_phase)
	{
	case Phase::Wait:
		updateWait();
		break;

	case Phase::Input:
		updateInput();
		break;

	case Phase::Confirm:
		updateConfirm();
		break;

	case Phase::Done:
		updateDone();
		break;
	}
}

void GameScene::updateWait()
{
	const String me = IsCurrentA() ? U"A" : U"B";

	if (SimpleGUI::Button(U"{}さん、準備OK"_fmt(me), Vec2{ 300,400 }, 200) || KeyEnter.down())
	{
		m_phase = Phase::Input;
		m_ownAnswer.active = true;
	}
}

void GameScene::updateInput()
{
	SimpleGUI::TextBox(m_ownAnswer, OwnBoxPos, BoxWidth, MaxAnswerChars);
	SimpleGUI::TextBox(m_guess, GuessBoxPos, BoeWidth, MaxAnswerChars);

	const bool ownFilled = (not m_ownAnswer.text.trimmed().isEmpty());
	const bool guessFilled = (not m_guess.text.trimmed().isEmpty());
	const bool ready = ownFilled && guessFilled;

	if (m_ownAnswer.enterKey)
	{
		m_ownAnswer.active = false;
		m_guess.active = true;
		m_guess.cursorPos = m_guess.text.size();
	}
	bool submit = SimpleGUI::Button(U"決定", Vec2{ 325,450 }, 150, ready);

	if (m_guess.enterKey)
	{
		if (ready)
		{
			submit = true;
		}
		else if (not ownFilled)
		{
			m_guess.active = false;
			m_ownAnswer.active = true;
			m_ownAnswer.cursorPos = m_ownAnswer.text.size();
		}
	}

	if (submit)
	{
		m_ownAnswer.active = false;
		m_guess.active = false;
		m_phase = Phase::Confirm;
	}
}

void GameScene::updateConfirm()
{
}

void GameScene::updateDone()
{
}

void GameScene::updateWait() const
{
}

void GameScene::updateInput() const
{
}

void GameScene::updateConfirm() const
{
}

void GameScene::updateDone() const
{
}

void GameScene::drawProgress() const
{
}
