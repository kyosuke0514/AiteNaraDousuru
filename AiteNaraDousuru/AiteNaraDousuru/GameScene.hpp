#pragma once
#include <Siv3D.hpp>
#include "Common.hpp"

class GameScene : public App::Scene
{
public:
	GameScene(const InitData& init);
	void update() override;
	void draw() const override;

private:
	enum class Phase
	{
		Wait,
		Input,
		Confirm,
		Done,
	};

	Phase m_phase = Phase::Wait;
	int32 m_turn = 0;				//0=先行,1=後攻
	bool m_firstIsA = 0;			//先行がAか(1問ごとに交代)
	double m_doneTime = 0.0;		//完了画面を表示している時間
	bool m_isChangingScene = false;

	TextEditState m_ownAnswer;
	TextEditState m_guess;

	bool IsCurrentA() const { return(m_turn == 0) == m_firstIsA; }

	void updateWait();
	void updateInput();
	void updateConfirm();
	void updateDone();

	void updateWait()const;
	void updateInput()const;
	void updateConfirm()const;
	void updateDone()const;
	void drawProgress()const;

	static constexpr double DoneDuration = 1.6;
};

