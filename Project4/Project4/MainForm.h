#pragma once
#include "TicTacToe.h"

namespace TicTacToeGUI {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    public ref class MainForm : public Form
    {
    private:
        Panel^ startPanel;
        Panel^ gamePanel;
        array<Button^>^ buttons;
        Label^ statusLabel;
        Button^ pvpButton;
        Button^ pvcButton;
        Button^ restartButton;
        Label^ titleLabel;
        Timer^ computerTimer;

        MyList<MyList<char>>* board;
        char currentPlayer;
        bool isPlayerVsComputer;

    public:
        MainForm(void)
        {
            board = nullptr;
            isPlayerVsComputer = false;
            InitializeComponent();
            ShowStartPage();

            // Initialize computer timer
            computerTimer = gcnew Timer();
            computerTimer->Interval = 500; // 0.5 second delay
            computerTimer->Tick += gcnew EventHandler(this, &MainForm::OnComputerTimerTick);
        }

    private:
        void InitializeComponent(void)
        {
            this->Text = "Tic Tac Toe";
            this->ClientSize = Drawing::Size(500, 600); //w-h pixels
            this->BackColor = Drawing::Color::FromArgb(45, 45, 48);

            // Create panels
            CreateStartPanel();
            CreateGamePanel();
        }

        void CreateStartPanel()
        {
            startPanel = gcnew Panel();
            startPanel->Size = Drawing::Size(500, 600);
            startPanel->BackColor = Drawing::Color::Transparent;

            // Title label
            titleLabel = gcnew Label();
            titleLabel->Text = "TIC TAC TOE";
            titleLabel->Font = gcnew Drawing::Font("Arial", 36, Drawing::FontStyle::Bold);
            titleLabel->ForeColor = Drawing::Color::LightSeaGreen;
            titleLabel->Size = Drawing::Size(400, 60);
            titleLabel->Location = Drawing::Point(50, 100);
            titleLabel->TextAlign = Drawing::ContentAlignment::MiddleCenter;
            startPanel->Controls->Add(titleLabel);

            // Player vs Player button
            pvpButton = gcnew Button();
            pvpButton->Text = "Player vs Player";
            pvpButton->Font = gcnew Drawing::Font("Arial", 16, Drawing::FontStyle::Bold);
            pvpButton->Size = Drawing::Size(200, 60);
            pvpButton->Location = Drawing::Point(150, 200);
            pvpButton->BackColor =Drawing::Color::LightSeaGreen;
            pvpButton->ForeColor = Drawing::Color::White;
            pvpButton->FlatStyle = FlatStyle::Flat;
            pvpButton->FlatAppearance->BorderSize = 0;
            pvpButton->Click += gcnew EventHandler(this, &MainForm::OnPVPClick);
            startPanel->Controls->Add(pvpButton);

            // Player vs Computer button
            pvcButton = gcnew Button();
            pvcButton->Text = "Player vs Computer";
            pvcButton->Font = gcnew Drawing::Font("Arial", 16, Drawing::FontStyle::Bold);
            pvcButton->Size = Drawing::Size(200, 60);
            pvcButton->Location = Drawing::Point(150, 280);
            pvcButton->BackColor = Drawing::Color::LightSeaGreen;
            pvcButton->ForeColor = Drawing::Color::White;
            pvcButton->FlatStyle = Windows::Forms::FlatStyle::Flat;
            pvcButton->FlatAppearance->BorderSize = 0;
            pvcButton->Click += gcnew EventHandler(this, &MainForm::OnPVCClick);
            startPanel->Controls->Add(pvcButton);

            this->Controls->Add(startPanel);
        }

        void CreateGamePanel()
        {
            gamePanel = gcnew Panel();
            gamePanel->Size = Drawing::Size(500, 600);
            gamePanel->Visible = false;

            // Create game board buttons
            buttons = gcnew array<Button^>(9);
            Drawing::Color buttonColor = Drawing::Color::FromArgb(62, 62, 66);

            for (int i = 0; i < 9; i++) {
                buttons[i] = gcnew Button();
                buttons[i]->Size = Drawing::Size(100, 100);
                buttons[i]->Font = gcnew Drawing::Font("Segoe UI", 36, Drawing::FontStyle::Bold);
                buttons[i]->Location = Drawing::Point(100 + (i % 3) * 110,100 + (i / 3) * 110);
                buttons[i]->BackColor = buttonColor;
                buttons[i]->ForeColor = Drawing::Color::White;
                buttons[i]->FlatStyle = Windows::Forms::FlatStyle::Flat;
                buttons[i]->FlatAppearance->BorderSize = 1;
                buttons[i]->FlatAppearance->BorderColor = Drawing::Color::Gray;
                buttons[i]->Tag = i;
                buttons[i]->Click += gcnew EventHandler(this, &MainForm::OnButtonClick);
                gamePanel->Controls->Add(buttons[i]);
            }

            // Status label
            statusLabel = gcnew Label();
            statusLabel->Text = "Player X's turn";
            statusLabel->Font = gcnew Drawing::Font("Arial", 16,Drawing::FontStyle::Bold);
            statusLabel->Location = Drawing::Point(150, 450);
            statusLabel->Size = Drawing::Size(200, 30);
            statusLabel->ForeColor = Drawing::Color::LightSeaGreen;
            statusLabel->TextAlign = Drawing::ContentAlignment::MiddleCenter;
            gamePanel->Controls->Add(statusLabel);

            // Restart button
            restartButton = gcnew Button();
            restartButton->Text = "RESTART";
            restartButton->Font = gcnew Drawing::Font("Arial", 14, Drawing::FontStyle::Bold);
            restartButton->Size = Drawing::Size(120, 40);
            restartButton->Location = Drawing::Point(190, 500);
            restartButton->BackColor = Drawing::Color::FromArgb(70, 70, 74);
            restartButton->ForeColor = Drawing::Color::White;
            restartButton->FlatStyle = Windows::Forms::FlatStyle::Flat;
            restartButton->FlatAppearance->BorderSize = 0;
            restartButton->Click += gcnew EventHandler(this, &MainForm::OnRestartClick);
            gamePanel->Controls->Add(restartButton);

            this->Controls->Add(gamePanel);
        }

        void ShowStartPage()
        {
            startPanel->Visible = true;
            gamePanel->Visible = false;
        }

        void ShowGamePage()
        {
            InitializeGame();
            startPanel->Visible = false;
            gamePanel->Visible = true;
        }

        void InitializeGame()
        {
            if (board != nullptr) {
                delete board;
                board = nullptr;
            }
            board = new MyList<MyList<char>>(buildBoard());
            currentPlayer = 'X';
            statusLabel->Text = "Player X's turn";
            statusLabel->ForeColor = Drawing::Color::LightSeaGreen;

            for (int i = 0; i < buttons->Length; i++) {
                buttons[i]->Text = "";
                buttons[i]->Enabled = true;
                buttons[i]->BackColor = Drawing::Color::FromArgb(62, 62, 66);
                buttons[i]->ForeColor = Drawing::Color::White;
            }

            // Stop computer timer if running
            computerTimer->Stop();
        }

        void OnPVPClick(Object^ sender, EventArgs^ e)
        {
            isPlayerVsComputer = false;
            ShowGamePage();
        }

        void OnPVCClick(Object^ sender, EventArgs^ e)
        {
            isPlayerVsComputer = true;
            ShowGamePage();
        }

        void OnRestartClick(Object^ sender, EventArgs^ e)
        {
            InitializeGame();
        }

        void MakeComputerMove()
        {
            if (!isPlayerVsComputer || currentPlayer != 'O')
                return;

            makeComputerMove(*board);

            // Update the UI to reflect the computer's move
            for (int i = 0; i < 9; i++) {
                int row = i / 3;
                int col = i % 3;
                Node<char>* cell = getCell(*board, row, col);
                if (cell && cell->data == 'O' && buttons[i]->Text == "") {
                    buttons[i]->Text = "O";
                    buttons[i]->ForeColor = Drawing::Color::LightCoral;
                    buttons[i]->Enabled = false;
                    break; // Computer made one move
                }
            }

            // Check win
            if (checkWin(*board, 'O')) {
                statusLabel->Text = "Computer Wins!";
                statusLabel->ForeColor = Drawing::Color::LightCoral;
                DisableBoard();
                computerTimer->Stop();
                return;
            }

            // Check draw
            if (checkDraw(*board)) {
                statusLabel->Text = "Draw Game!";
                statusLabel->ForeColor = Drawing::Color::Gold;
                computerTimer->Stop();
                return;
            }

            // Switch to player
            currentPlayer = 'X';
            statusLabel->Text = "Your turn";
            statusLabel->ForeColor = Drawing::Color::LightSeaGreen;
        }

        void OnComputerTimerTick(Object^ sender, EventArgs^ e)
        {
            computerTimer->Stop();
            MakeComputerMove();
        }

        void OnButtonClick(Object^ sender, EventArgs^ e)
        {
            Button^ btn = (Button^)sender;
            int index = (int)btn->Tag;

            int row = index / 3;
            int col = index % 3;

            if (!makeMove(*board, row, col, currentPlayer))
                return;

            // Convert char to String properly
            btn->Text = gcnew String(currentPlayer, 1);

            // Set colors based on player
            if (currentPlayer == 'X') {
                btn->ForeColor = Drawing::Color::LightSeaGreen;
                statusLabel->ForeColor = Drawing::Color::LightCoral;
            }
            else {
                btn->ForeColor = Drawing::Color::LightCoral;
                statusLabel->ForeColor = Drawing::Color::LightSeaGreen;
            }

            btn->Enabled = false;

            if (checkWin(*board, currentPlayer)) {
                if (isPlayerVsComputer && currentPlayer == 'X') {
                    statusLabel->Text = "You Win!";
                    statusLabel->ForeColor = Drawing::Color::LightSeaGreen;
                }
                else if (isPlayerVsComputer && currentPlayer == 'O') {
                    statusLabel->Text = "Computer Wins!";
                    statusLabel->ForeColor = Drawing::Color::LightCoral;
                }
                else if (currentPlayer == 'X') {
                    statusLabel->Text = "Player X Wins!";
                    statusLabel->ForeColor = Drawing::Color::LightSeaGreen;
                }
                else {
                    statusLabel->Text = "Player O Wins!";
                    statusLabel->ForeColor = Drawing::Color::LightCoral;
                }
                DisableBoard();
                computerTimer->Stop();
                return;
            }

            if (checkDraw(*board)) {
                statusLabel->Text = "Draw Game!";
                statusLabel->ForeColor = Drawing::Color::Gold;
                computerTimer->Stop();
                return;
            }

            // Switch player
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';

            // PvC mode handling
            if (isPlayerVsComputer) {
                if (currentPlayer == 'O') {
                    statusLabel->Text = "Computer's turn...";
                    statusLabel->ForeColor = Drawing::Color::LightCoral;
                    // Start timer for computer move
                    computerTimer->Start();
                }
                else {
                    statusLabel->Text = "Your turn";
                    statusLabel->ForeColor = Drawing::Color::LightSeaGreen;
                }
            }
            else {
                // PvP mode
                statusLabel->Text = "Player " + gcnew String(currentPlayer, 1) + "'s turn";
                if (currentPlayer == 'X') {
                    statusLabel->ForeColor = Drawing::Color::LightSeaGreen;
                }
                else {
                    statusLabel->ForeColor = Drawing::Color::LightCoral;
                }
            }
        }

        void DisableBoard()
        {
            for (int i = 0; i < buttons->Length; i++) {
                buttons[i]->Enabled = false;
            }
        }

    protected:
        ~MainForm()
        {
            if (board != nullptr) {
                delete board;
                board = nullptr;
            }
            // Clean up timer
            if (computerTimer != nullptr) {
                delete computerTimer;
            }
        }
    };
}