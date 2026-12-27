#include "UI/screens/LoginScreen.h"
#include "UI/components/Admin/RoundedRectRenderer.h"
#include "UI/components/Admin/FontManager.h"
#include "utils/FileUtils.h"
#include "core/AppState.h"
#include "core/AppRole.h"
#include <SFML/Graphics.hpp>
#include <cmath>

using namespace sf;
using namespace std;

static string loginUtf8(const wstring& text) {
    const auto bytes = String(text).toUtf8();
    return string(bytes.begin(), bytes.end());
}

LoginScreen::LoginScreen(const Font& fontRef, AuthService& authRef)
    : auth(authRef),
      font(fontRef),
      boldFont(FontManager::instance().bold()),
      statusColor(Color(220, 38, 38)),
      forgotMsgColor(Color(220, 38, 38))
{
    ifstream saved("remembered-email.txt");
    string email;
    if (getline(saved, email) && auth.emailExists(email)) {
        emailInput = String::fromUtf8(email.begin(), email.end()).toWideString();
        rememberMe = true;
    }
    if (FileUtils::safeLoadFromFile(logoTexture, "assets/elements/cinexine_logo.png") ||
        FileUtils::safeLoadFromFile(logoTexture, "assets/elements/icon.png")) {
        logoTexture.setSmooth(true);
        (void)logoTexture.generateMipmap();
        logoSprite.emplace(logoTexture);
    }

    if (FileUtils::safeLoadFromFile(bgTexture, "assets/images/login_bg.jpg")) {
        bgTexture.setSmooth(true);
        bgSprite.emplace(bgTexture);
    }
}

wstring LoginScreen::bullets(size_t n) {
    return wstring(n, L'\u2022');
}

void LoginScreen::drawDotGrid(RenderTarget& target, float W, float H) {
    const float step = 28.f;
    CircleShape dot(1.2f, 8);
    dot.setFillColor(Color(203, 213, 225, 120)); // Soft slate dot

    for (float y = 50.f; y < H - 40.f; y += step) {
        for (float x = 20.f; x < W - 20.f; x += step) {
            dot.setPosition({x, y});
            target.draw(dot);
        }
    }
}

void LoginScreen::drawVectorEye(RenderTarget& target, Vector2f pos, bool open, bool hovered) {
    Color col = hovered ? Color(8, 125, 181) : Color(148, 163, 184);

    CircleShape outer(8.f, 24);
    outer.setFillColor(Color::Transparent);
    outer.setOutlineThickness(1.6f);
    outer.setOutlineColor(col);
    outer.setScale({1.3f, 0.75f});
    outer.setPosition({pos.x - 10.f, pos.y - 6.f});
    target.draw(outer);

    CircleShape pupil(3.f, 16);
    pupil.setFillColor(col);
    pupil.setPosition({pos.x - 3.f, pos.y - 3.f});
    target.draw(pupil);

    if (!open) {
        RectangleShape slash({22.f, 1.8f});
        slash.setFillColor(col);
        slash.setRotation(degrees(-45.f));
        slash.setPosition({pos.x - 7.f, pos.y + 7.f});
        target.draw(slash);
    }
}

void LoginScreen::drawVectorLock(RenderTarget& target, Vector2f pos, Color color) {
    // Shackle
    RoundedRectRenderer::draw(target, {pos.x + 2.f, pos.y - 6.f}, {10.f, 8.f}, 4.f, Color::Transparent, 1.8f, color);

    // Body
    RoundedRectRenderer::draw(target, {pos.x, pos.y}, {14.f, 11.f}, 2.5f, color);

    // Keyhole
    CircleShape dot(1.5f, 8);
    dot.setFillColor(Color::White);
    dot.setPosition({pos.x + 5.5f, pos.y + 2.5f});
    target.draw(dot);

    RectangleShape stem({1.5f, 3.5f});
    stem.setFillColor(Color::White);
    stem.setPosition({pos.x + 6.25f, pos.y + 4.5f});
    target.draw(stem);
}

void LoginScreen::drawVectorUser(RenderTarget& target, Vector2f pos, Color color) {
    CircleShape head(4.f, 16);
    head.setFillColor(Color::Transparent);
    head.setOutlineThickness(1.6f);
    head.setOutlineColor(color);
    head.setPosition({pos.x + 4.f, pos.y - 1.f});
    target.draw(head);

    RoundedRectRenderer::draw(target, {pos.x, pos.y + 9.f}, {16.f, 7.f}, 3.5f, Color::Transparent, 1.6f, color);
}

void LoginScreen::drawVectorClapper(RenderTarget& target, Vector2f pos, Color color) {
    RoundedRectRenderer::draw(target, pos, {24.f, 20.f}, 3.f, color);

    RectangleShape cut1({3.f, 6.f});
    cut1.setFillColor(Color(8, 125, 181));
    cut1.setPosition({pos.x + 4.f, pos.y});
    target.draw(cut1);

    RectangleShape cut2({3.f, 6.f});
    cut2.setFillColor(Color(8, 125, 181));
    cut2.setPosition({pos.x + 11.f, pos.y});
    target.draw(cut2);

    RectangleShape cut3({3.f, 6.f});
    cut3.setFillColor(Color(8, 125, 181));
    cut3.setPosition({pos.x + 18.f, pos.y});
    target.draw(cut3);
}

void LoginScreen::drawVectorFilm(RenderTarget& target, Vector2f pos, Color color) {
    RoundedRectRenderer::draw(target, pos, {18.f, 14.f}, 2.5f, Color::Transparent, 1.5f, color);
    RectangleShape line1({3.f, 8.f});
    line1.setFillColor(color);
    line1.setPosition({pos.x + 3.f, pos.y + 3.f});
    target.draw(line1);

    RectangleShape line2({3.f, 8.f});
    line2.setFillColor(color);
    line2.setPosition({pos.x + 8.f, pos.y + 3.f});
    target.draw(line2);

    RectangleShape line3({3.f, 8.f});
    line3.setFillColor(color);
    line3.setPosition({pos.x + 13.f, pos.y + 3.f});
    target.draw(line3);
}

void LoginScreen::drawVectorCalendar(RenderTarget& target, Vector2f pos, Color color) {
    RoundedRectRenderer::draw(target, pos, {18.f, 15.f}, 2.5f, Color::Transparent, 1.5f, color);
    
    RectangleShape bar({18.f, 3.5f});
    bar.setFillColor(color);
    bar.setPosition(pos);
    target.draw(bar);

    RectangleShape pin1({2.f, 2.5f});
    pin1.setFillColor(color);
    pin1.setPosition({pos.x + 4.f, pos.y - 2.f});
    target.draw(pin1);

    RectangleShape pin2({2.f, 2.5f});
    pin2.setFillColor(color);
    pin2.setPosition({pos.x + 12.f, pos.y - 2.f});
    target.draw(pin2);
}

void LoginScreen::drawVectorTicket(RenderTarget& target, Vector2f pos, Color color) {
    RoundedRectRenderer::draw(target, pos, {18.f, 13.f}, 2.5f, Color::Transparent, 1.5f, color);

    CircleShape dot1(1.5f, 8);
    dot1.setFillColor(color);
    dot1.setPosition({pos.x + 4.f, pos.y + 5.f});
    target.draw(dot1);

    RectangleShape dash({6.f, 1.5f});
    dash.setFillColor(color);
    dash.setPosition({pos.x + 8.f, pos.y + 6.f});
    target.draw(dash);
}

void LoginScreen::drawVectorCup(RenderTarget& target, Vector2f pos, Color color) {
    ConvexShape cup(4);
    cup.setPoint(0, {pos.x + 2.f, pos.y + 3.f});
    cup.setPoint(1, {pos.x + 16.f, pos.y + 3.f});
    cup.setPoint(2, {pos.x + 13.f, pos.y + 16.f});
    cup.setPoint(3, {pos.x + 5.f, pos.y + 16.f});
    cup.setFillColor(Color::Transparent);
    cup.setOutlineThickness(1.5f);
    cup.setOutlineColor(color);
    target.draw(cup);

    CircleShape top1(3.f, 10);
    top1.setFillColor(color);
    top1.setPosition({pos.x + 3.f, pos.y - 1.f});
    target.draw(top1);

    CircleShape top2(3.f, 10);
    top2.setFillColor(color);
    top2.setPosition({pos.x + 8.f, pos.y - 2.f});
    target.draw(top2);

    CircleShape top3(3.f, 10);
    top3.setFillColor(color);
    top3.setPosition({pos.x + 12.f, pos.y - 1.f});
    target.draw(top3);
}

void LoginScreen::drawVectorChart(RenderTarget& target, Vector2f pos, Color color) {
    RoundedRectRenderer::draw(target, pos, {18.f, 15.f}, 2.5f, Color::Transparent, 1.5f, color);

    RectangleShape b1({2.5f, 5.f});
    b1.setFillColor(color);
    b1.setPosition({pos.x + 3.5f, pos.y + 7.f});
    target.draw(b1);

    RectangleShape b2({2.5f, 9.f});
    b2.setFillColor(color);
    b2.setPosition({pos.x + 7.5f, pos.y + 3.f});
    target.draw(b2);

    RectangleShape b3({2.5f, 7.f});
    b3.setFillColor(color);
    b3.setPosition({pos.x + 11.5f, pos.y + 5.f});
    target.draw(b3);
}

void LoginScreen::drawVectorPos(RenderTarget& target, Vector2f pos, Color color) {
    RoundedRectRenderer::draw(target, pos, {18.f, 14.f}, 2.5f, Color::Transparent, 1.6f, color);

    CircleShape head(2.f, 10);
    head.setFillColor(color);
    head.setPosition({pos.x + 3.5f, pos.y + 4.f});
    target.draw(head);

    RectangleShape line1({6.f, 1.5f});
    line1.setFillColor(color);
    line1.setPosition({pos.x + 9.f, pos.y + 4.f});
    target.draw(line1);

    RectangleShape line2({6.f, 1.5f});
    line2.setFillColor(color);
    line2.setPosition({pos.x + 9.f, pos.y + 8.f});
    target.draw(line2);
}

void LoginScreen::drawVectorHeaderScreen(RenderTarget& target, Vector2f pos, Color color) {
    RoundedRectRenderer::draw(target, pos, {18.f, 13.f}, 2.5f, Color::Transparent, 1.6f, color);

    RectangleShape stand({3.f, 4.f});
    stand.setFillColor(color);
    stand.setPosition({pos.x + 7.5f, pos.y + 13.f});
    target.draw(stand);

    RectangleShape base({11.f, 2.f});
    base.setFillColor(color);
    base.setPosition({pos.x + 3.5f, pos.y + 16.f});
    target.draw(base);
}

void LoginScreen::drawVectorAdminUser(RenderTarget& target, Vector2f pos, Color color) {
    CircleShape head(4.5f, 16);
    head.setFillColor(Color::Transparent);
    head.setOutlineThickness(1.6f);
    head.setOutlineColor(color);
    head.setPosition({pos.x + 3.f, pos.y - 1.f});
    target.draw(head);

    RoundedRectRenderer::draw(target, {pos.x - 2.f, pos.y + 10.f}, {15.f, 8.f}, 3.5f, Color::Transparent, 1.6f, color);

    CircleShape gear(3.2f, 12);
    gear.setFillColor(Color::Transparent);
    gear.setOutlineThickness(1.5f);
    gear.setOutlineColor(color);
    gear.setPosition({pos.x + 13.f, pos.y + 8.5f});
    target.draw(gear);

    CircleShape gearHole(1.2f, 8);
    gearHole.setFillColor(color);
    gearHole.setPosition({pos.x + 15.f, pos.y + 10.5f});
    target.draw(gearHole);
}

void LoginScreen::drawVectorArrow(RenderTarget& target, Vector2f pos, Color color) {
    // Arrow shaft
    RectangleShape line({13.f, 2.2f});
    line.setFillColor(color);
    line.setPosition({pos.x, pos.y + 1.f});
    target.draw(line);

    // Arrow tip
    ConvexShape tip(3);
    tip.setPoint(0, {pos.x + 13.f, pos.y - 4.f});
    tip.setPoint(1, {pos.x + 18.5f, pos.y + 2.1f});
    tip.setPoint(2, {pos.x + 13.f, pos.y + 8.2f});
    tip.setFillColor(color);
    target.draw(tip);
}

void LoginScreen::handleEvent(const Event& event, AppState& state, string& user, string& email, bool& successFlag) {
    (void)user;
    (void)email;
    (void)state;

    if (const auto* keyEvent = event.getIf<Event::KeyPressed>()) {
        auto code = keyEvent->code;
        if (code == Keyboard::Key::Escape) {
            if (isForgotMode) {
                isForgotMode = false;
                forgotMsg = L"";
                return;
            }
        }
        if (!isForgotMode) {
            if (code == Keyboard::Key::Tab) {
                bool e = emailActive, p = passActive;
                emailActive = !e && !p ? true : !e;
                passActive  = !emailActive;
                caretVisible = true;
                caretClock.restart();
            } 
            else if (code == Keyboard::Key::Backspace) {
                if (emailActive && !emailInput.empty()) {
                    emailInput.pop_back();
                    caretVisible = true;
                    caretClock.restart();
                }
                else if (passActive && !passInput.empty()) {
                    passInput.pop_back();
                    caretVisible = true;
                    caretClock.restart();
                }
            } 
            else if (code == Keyboard::Key::Enter) {
                string uStr = loginUtf8(emailInput);
                string pStr = loginUtf8(passInput);
                
                if (auth.login(uStr, pStr)) {
                    User* uObj = auth.getUser(uStr);
                    if (uObj && uObj->getRole() == AppRole::Admin) {
                        statusColor = Color(21, 128, 61);
                        statusMessage = L"Đăng nhập Quản trị viên thành công!";
                        loginSuccess = true;
                        successFlag = true;
                        loggedUser = uStr;
                        loginClock.restart();
                    } else {
                        auth.logout();
                        statusColor = Color(220, 38, 38);
                        statusMessage = L"Tài khoản không có quyền Quản trị viên.";
                    }
                } 
                else {
                    statusColor = Color(220, 38, 38);
                    statusMessage = L"Sai thông tin email hoặc mật khẩu.";
                }
            }
        } else {
            // Forgot password modal
            if (code == Keyboard::Key::Tab) {
                if (forgotEmailActive) { forgotEmailActive = false; forgotPhoneActive = true; }
                else if (forgotPhoneActive) { forgotPhoneActive = false; forgotPassActive = true; }
                else { forgotPassActive = false; forgotEmailActive = true; }
            }
            else if (code == Keyboard::Key::Backspace) {
                if (forgotEmailActive && !forgotEmailInput.empty()) forgotEmailInput.pop_back();
                else if (forgotPhoneActive && !forgotPhoneInput.empty()) forgotPhoneInput.pop_back();
                else if (forgotPassActive && !forgotPassInput.empty()) forgotPassInput.pop_back();
            }
            else if (code == Keyboard::Key::Enter) {
                submitForgot();
            }
        }
    }
        if (const auto* textEvent = event.getIf<Event::TextEntered>()) {
        char32_t unicode = textEvent->unicode;
        if (unicode >= 32 && unicode != 127) {
            if (!isForgotMode) {
                if (emailActive && emailInput.size() < 48) {
                    emailInput.push_back((wchar_t)unicode);
                    caretVisible = true;
                    caretClock.restart();
                }
                else if (passActive && passInput.size() < 48) {
                    passInput.push_back((wchar_t)unicode);
                    caretVisible = true;
                    caretClock.restart();
                }
            } else {
                if (forgotEmailActive && forgotEmailInput.size() < 48) forgotEmailInput.push_back((wchar_t)unicode);
                else if (forgotPhoneActive && forgotPhoneInput.size() < 12) forgotPhoneInput.push_back((wchar_t)unicode);
                else if (forgotPassActive && forgotPassInput.size() < 48) forgotPassInput.push_back((wchar_t)unicode);
            }
        }
    }
}

bool LoginScreen::update(Vector2f mouse, bool mousePressed, string& currentUser, string& currentUserEmail, AppState& state) {
    // ENLARGED DIMENSIONS (Phóng to tràn viền, hiện đại & thoáng đãng)
    const float cardW = 1520.f;
    const float cardH = 820.f;
    const float cardX = (1728.f - cardW) / 2.f; // 104.f
    const float cardY = (972.f - cardH) / 2.f;  // 76.f
    const float leftW = 490.f;
    const float rightX = cardX + leftW;         // 594.f
    const float rightW = cardW - leftW;         // 1030.f
    const float formW = 550.f;
    const float formX = rightX + (rightW - formW) / 2.f; // 834.f

    FloatRect emailBoxBounds({formX, cardY + 224.f}, {formW, 52.f});
    FloatRect passBoxBounds({formX, cardY + 324.f}, {formW, 52.f});
    FloatRect eyeBounds({formX + formW - 46.f, cardY + 324.f}, {44.f, 52.f});
    FloatRect checkBounds({formX, cardY + 394.f}, {180.f, 26.f});
    FloatRect forgotBounds({formX + formW - 140.f, cardY + 394.f}, {140.f, 26.f});
    FloatRect btnBounds({formX, cardY + 436.f}, {formW, 54.f});
    FloatRect posBtnBounds({formX, cardY + 580.f}, {formW, 50.f});
    FloatRect linkRegBounds({formX + 40.f, cardY + 662.f}, {470.f, 28.f});

    // Hover states
    eyeHovered = eyeBounds.contains(mouse);
    checkHovered = checkBounds.contains(mouse);
    linkForgotHovered = forgotBounds.contains(mouse);
    btnHovered = btnBounds.contains(mouse);
    posBtnHovered = posBtnBounds.contains(mouse);
    linkCreateHovered = linkRegBounds.contains(mouse);

    if (isForgotMode) {
        const float fCardX = (1728.f - 560.f) / 2.f;   // identical geometry to draw()
        const float fCardY = (972.f - 400.f) / 2.f;
        FloatRect fEmailBox({fCardX + 40.f, fCardY + 100.f}, {480.f, 44.f});
        FloatRect fPhoneBox({fCardX + 40.f, fCardY + 156.f}, {480.f, 44.f});
        FloatRect fPassBox({fCardX + 40.f, fCardY + 212.f}, {480.f, 44.f});
        FloatRect fCloseBtn({fCardX + 40.f, fCardY + 306.f}, {230.f, 46.f});
        FloatRect fSubmitBtn({fCardX + 290.f, fCardY + 306.f}, {230.f, 46.f});

        forgotCloseHovered = fCloseBtn.contains(mouse);
        forgotBtnHovered = fSubmitBtn.contains(mouse);

        if (mousePressed) {
            forgotEmailActive = fEmailBox.contains(mouse);
            forgotPhoneActive = fPhoneBox.contains(mouse);
            forgotPassActive  = fPassBox.contains(mouse);

            if (forgotCloseHovered) {
                isForgotMode = false;
                forgotMsg = L"";
                forgotPhoneInput.clear();
                forgotPassInput.clear();
            }
            else if (forgotBtnHovered) {
                submitForgot();
            }
        }
        return false;
    }
    if (mousePressed) {
        if (eyeHovered) {
            showPassword = !showPassword;
        } else if (emailBoxBounds.contains(mouse)) {
            emailActive = true;
            passActive = false;
            caretVisible = true;
            caretClock.restart();
        } else if (passBoxBounds.contains(mouse)) {
            passActive = true;
            emailActive = false;
            caretVisible = true;
            caretClock.restart();
        } else {
            emailActive = false;
            passActive = false;
        }

        if (checkHovered) {
            rememberMe = !rememberMe;
        }

        if (btnHovered) {
            string u = loginUtf8(emailInput);
            string p = loginUtf8(passInput);
            if (auth.login(u, p)) {
                User* uObj = auth.getUser(u);
                if (uObj && uObj->getRole() == AppRole::Admin) {
                    statusColor = Color(21, 128, 61);
                    statusMessage = L"Đăng nhập Quản trị viên thành công!";
                    loginSuccess = true;
                    loggedUser = u;
                    loginClock.restart();
                } else {
                    auth.logout();
                    statusColor = Color(220, 38, 38);
                    statusMessage = L"Tài khoản không có quyền Quản trị viên.";
                }
            } else {
                statusColor = Color(220, 38, 38);
                statusMessage = L"Sai thông tin email hoặc mật khẩu.";
            }
        }

        if (linkCreateHovered) {
            state = AppState::REGISTER;
        }

        if (linkForgotHovered) {
            isForgotMode = true;
            forgotEmailInput = emailInput;
            forgotPassInput = L"";
            forgotPhoneInput = L"";
            forgotMsg = L"";
        }

        if (posBtnHovered) {
            auto* repo = auth.getRepository();
            const auto* primary = repo->findByEmail("admin@cinexine.vn");
            const auto* alternate = repo->findByEmail("admin@cinema.com");
            if (primary && primary->getRole() == AppRole::Admin) {
                emailInput = L"admin@cinexine.vn";
            } else if (alternate && alternate->getRole() == AppRole::Admin) {
                emailInput = L"admin@cinema.com";
            } else {
                passInput.clear();
                statusColor = Color(220, 38, 38);
                statusMessage = L"Không có tài khoản POS mặc định. Vui lòng nhập tài khoản quản trị.";
                return false;
            }
            passInput = L"admin123";
            statusColor = Color(21, 128, 61);
            statusMessage = L"Đã nạp sẵn tài khoản Admin POS!";
        }
    }

    // Caret blink
    if (caretClock.getElapsedTime().asSeconds() >= 0.5f) {
        caretVisible = !caretVisible;
        caretClock.restart();
    }

    // Transition after login success
    if (loginSuccess && loginClock.getElapsedTime().asSeconds() >= 0.35f) {
        currentUserEmail = loggedUser;
        User* userObj = auth.getCurrentUser();
        loginSuccess = false;
        if (!userObj || !auth.isAdmin() || auth.getCurrentUserEmail() != loggedUser)
            return false;
        if (rememberMe) FileUtils::writeAtomic("remembered-email.txt", loggedUser);
        else {
            std::error_code ec;
            std::filesystem::remove("remembered-email.txt", ec);
        }
        currentUser = userObj->getUsername();
        state = AppState::ADMIN_DASHBOARD;
        return true; 
    }

    return false;
}

void LoginScreen::draw(RenderWindow& window) {
    const Vector2u winSize = window.getSize();
    const float W = (float)winSize.x;
    const float H = (float)winSize.y;

    // 1. Background (Cinema image with subtle dark scrim, or fallback off-white canvas)
    if (bgSprite) {
        Vector2u bSize = bgTexture.getSize();
        float scaleX = W / (float)bSize.x;
        float scaleY = H / (float)bSize.y;
        float scale = max(scaleX, scaleY);
        bgSprite->setScale({scale, scale});
        bgSprite->setPosition({(W - bSize.x * scale) / 2.f, (H - bSize.y * scale) / 2.f});
        window.draw(*bgSprite);

        RectangleShape scrim({W, H});
        scrim.setFillColor(Color(10, 18, 35, 110));
        window.draw(scrim);
    } else {
        RectangleShape bgCanvas({W, H});
        bgCanvas.setFillColor(Color(244, 246, 249));
        window.draw(bgCanvas);
        drawDotGrid(window, W, H);
    }

    // 2. Top Header Bar
    if (logoSprite) {
        float hScale = 22.f / (float)logoTexture.getSize().y;
        logoSprite->setScale({hScale, hScale});
        logoSprite->setPosition({24.f, 16.f});
        window.draw(*logoSprite);
    } else {
        drawVectorHeaderScreen(window, {24.f, 20.f}, bgSprite ? Color(241, 245, 249) : Color(30, 41, 59));
    }

    Text headerTitle(boldFont);
    headerTitle.setString(L"PBL2 \u2013 H\u1ec6 TH\u1ed0NG \u0110\u1eb6T V\u00c9 XEM PHIM K\u1ebeT H\u1ee2P TH\u1ed0NG K\u00ca PH\u00c2N T\u00cdCH DOANH THU");
    headerTitle.setCharacterSize(14);
    headerTitle.setFillColor(bgSprite ? Color(241, 245, 249) : Color(30, 41, 59));
    headerTitle.setPosition({56.f, 19.f});
    window.draw(headerTitle);

    // Top-right version pill badge (sized dynamically with even padding)
    Text verText(font, L"Phi\u00ean b\u1ea3n Desktop v2.4", 14);
    verText.setFillColor(Color(100, 116, 139));
    FloatRect vb = verText.getLocalBounds();
    float verPillW = vb.size.x + 28.f;
    float verPillH = 28.f;
    float verPillX = W - 72.f - verPillW;
    float verPillY = 14.f;
    RoundedRectRenderer::draw(window, {verPillX, verPillY}, {verPillW, verPillH}, 14.f, Color(226, 232, 240), 1.f, Color(203, 213, 225));
    verText.setPosition({
        std::round(verPillX + (verPillW - vb.size.x) / 2.f - vb.position.x),
        std::round(verPillY + (verPillH - vb.size.y) / 2.f - vb.position.y)
    });
    window.draw(verText);

    // Window control dots
    CircleShape dotRed(4.5f, 12);
    dotRed.setFillColor(Color(220, 38, 38));
    dotRed.setPosition({W - 55.f, 24.f});
    window.draw(dotRed);

    CircleShape dotYellow(4.5f, 12);
    dotYellow.setFillColor(Color(245, 158, 11));
    dotYellow.setPosition({W - 40.f, 24.f});
    CircleShape dotGreen(4.5f, 12);
    dotGreen.setFillColor(Color(21, 128, 61));
    dotGreen.setPosition({W - 25.f, 24.f});
    window.draw(dotGreen);

    // 3. Central Login Modal Card (ENLARGED & EXPANDED BORDER-TO-BORDER)
    const float cardW = 1520.f;
    const float cardH = 820.f;
    const float cardX = (W - cardW) / 2.f; // 104.f
    const float cardY = (H - cardH) / 2.f; // 76.f
    const float leftW = 490.f;
    const float rightX = cardX + leftW;
    const float rightW = cardW - leftW; // 1030.f

    // Soft drop shadow under the card
    RoundedRectRenderer::draw(window, {cardX - 5.f, cardY + 5.f}, {cardW + 10.f, cardH + 8.f}, 24.f, Color(0, 0, 0, 10));
    RoundedRectRenderer::draw(window, {cardX - 2.f, cardY + 2.f}, {cardW + 4.f, cardH + 4.f}, 22.f, Color(0, 0, 0, 15));

    // Right card body: Pure White (#FFFFFF)
    RoundedRectRenderer::draw(window, {cardX, cardY}, {cardW, cardH}, 22.f, Color::White, 1.f, Color(226, 232, 240));

    // Left Section: Ocean Blue Panel (#0077B6 / #0084C7)
    RoundedRectRenderer::draw(window, {cardX, cardY}, {leftW, cardH}, 22.f, Color(8, 125, 181));
    RectangleShape leftFiller({22.f, cardH});
    leftFiller.setFillColor(Color(8, 125, 181));
    leftFiller.setPosition({cardX + leftW - 22.f, cardY});
    window.draw(leftFiller);

    // ==========================================
    // 4. LEFT SECTION (Ocean Blue Brand Panel)
    // ==========================================
    const float leftPadX = cardX + 36.f; // 140.f
    const float featW = 418.f;
    const float featH = 68.f;

    // Top brand icon container
    if (logoSprite) {
        float targetH = 46.f;
        float scale = targetH / (float)logoTexture.getSize().y;
        logoSprite->setScale({scale, scale});
        logoSprite->setPosition({leftPadX, cardY + 44.f});
        window.draw(*logoSprite);

        float brandTextX = leftPadX + (float)logoTexture.getSize().x * scale + 12.f;

        Text brandTop(boldFont, L"CINECORE ENTERPRISE", 14);
        brandTop.setFillColor(Color(255, 255, 255, 210));
        brandTop.setPosition({brandTextX, cardY + 44.f});
        window.draw(brandTop);

        Text brandMain(boldFont, L"CineCore", 24);
        brandMain.setFillColor(Color::White);
        brandMain.setPosition({brandTextX, cardY + 59.f});
        window.draw(brandMain);
    } else {
        RoundedRectRenderer::draw(window, {leftPadX, cardY + 42.f}, {50.f, 50.f}, 12.f, Color(255, 255, 255, 38));
        drawVectorClapper(window, {leftPadX + 13.f, cardY + 57.f}, Color::White);

        Text brandTop(boldFont, L"CINECORE ENTERPRISE", 14);
        brandTop.setFillColor(Color(255, 255, 255, 210));
        brandTop.setPosition({leftPadX + 64.f, cardY + 44.f});
        window.draw(brandTop);

        Text brandMain(boldFont, L"PBL2", 24);
        brandMain.setFillColor(Color::White);
        brandMain.setPosition({leftPadX + 64.f, cardY + 60.f});
        window.draw(brandMain);
    }

    // Thin white divider
    RectangleShape brandLine({featW, 1.f});
    brandLine.setFillColor(Color(255, 255, 255, 50));
    brandLine.setPosition({leftPadX, cardY + 110.f});
    window.draw(brandLine);

    // Section title
    Text modelTitle(boldFont, L"C\u00c1C CH\u1ee8C N\u0102NG C\u1ed0T L\u00d5I", 14);
    modelTitle.setFillColor(Color(255, 255, 255, 230));
    modelTitle.setPosition({leftPadX, cardY + 126.f});
    window.draw(modelTitle);

    // 6 Feature Highlight Items
    const float fY0 = cardY + 158.f;
    const float fSpacing = 82.f;

    // Item 1: Quản lý phim
    const float fY_1 = fY0;
    RoundedRectRenderer::draw(window, {leftPadX, fY_1}, {featW, featH}, 12.f, Color(255, 255, 255, 26), 1.f, Color(255, 255, 255, 42));
    RoundedRectRenderer::draw(window, {leftPadX + 12.f, fY_1 + 11.f}, {46.f, 46.f}, 10.f, Color(255, 255, 255, 36));
    drawVectorFilm(window, {leftPadX + 26.f, fY_1 + 27.f}, Color::White);
    Text itm1Title(boldFont, L"Qu\u1ea3n l\u00fd phim", 17);
    itm1Title.setFillColor(Color::White);
    itm1Title.setPosition({leftPadX + 68.f, fY_1 + 11.f});
    window.draw(itm1Title);
    Text itm1Sub(font, L"Th\u00f4ng tin phim, poster, tr\u1ea1ng th\u00e1i", 17);
    itm1Sub.setFillColor(Color(226, 232, 240));
    itm1Sub.setPosition({leftPadX + 68.f, fY_1 + 36.f});
    window.draw(itm1Sub);

    // Item 2: Phòng chiếu & Lịch chiếu
    const float fY_2 = fY0 + fSpacing;
    RoundedRectRenderer::draw(window, {leftPadX, fY_2}, {featW, featH}, 12.f, Color(255, 255, 255, 26), 1.f, Color(255, 255, 255, 42));
    RoundedRectRenderer::draw(window, {leftPadX + 12.f, fY_2 + 11.f}, {46.f, 46.f}, 10.f, Color(255, 255, 255, 36));
    drawVectorCalendar(window, {leftPadX + 26.f, fY_2 + 26.5f}, Color::White);
    Text itm2Title(boldFont, L"Ph\u00f2ng chi\u1ebfu & L\u1ecbch chi\u1ebfu", 17);
    itm2Title.setFillColor(Color::White);
    itm2Title.setPosition({leftPadX + 68.f, fY_2 + 11.f});
    window.draw(itm2Title);
    Text itm2Sub(font, L"Ph\u00f2ng chi\u1ebfu, su\u1ea5t chi\u1ebfu, gi\u00e1 v\u00e9", 17);
    itm2Sub.setFillColor(Color(226, 232, 240));
    itm2Sub.setPosition({leftPadX + 68.f, fY_2 + 36.f});
    window.draw(itm2Sub);

    // Item 3: Vé & Khách hàng
    const float fY_3 = fY0 + fSpacing * 2.f;
    RoundedRectRenderer::draw(window, {leftPadX, fY_3}, {featW, featH}, 12.f, Color(255, 255, 255, 26), 1.f, Color(255, 255, 255, 42));
    RoundedRectRenderer::draw(window, {leftPadX + 12.f, fY_3 + 11.f}, {46.f, 46.f}, 10.f, Color(255, 255, 255, 36));
    drawVectorTicket(window, {leftPadX + 26.f, fY_3 + 27.5f}, Color::White);
    Text itm3Title(boldFont, L"V\u00e9 & Kh\u00e1ch h\u00e0ng", 17);
    itm3Title.setFillColor(Color::White);
    itm3Title.setPosition({leftPadX + 68.f, fY_3 + 11.f});
    window.draw(itm3Title);
    Text itm3Sub(font, L"\u0110\u1eb7t v\u00e9, t\u00e0i kho\u1ea3n, l\u1ecbch s\u1eed giao d\u1ecbch", 17);
    itm3Sub.setFillColor(Color(226, 232, 240));
    itm3Sub.setPosition({leftPadX + 68.f, fY_3 + 36.f});
    window.draw(itm3Sub);

    // Item 4: Combo & Khuyến mãi
    const float fY_4 = fY0 + fSpacing * 3.f;
    RoundedRectRenderer::draw(window, {leftPadX, fY_4}, {featW, featH}, 12.f, Color(255, 255, 255, 26), 1.f, Color(255, 255, 255, 42));
    RoundedRectRenderer::draw(window, {leftPadX + 12.f, fY_4 + 11.f}, {46.f, 46.f}, 10.f, Color(255, 255, 255, 36));
    drawVectorCup(window, {leftPadX + 26.f, fY_4 + 25.f}, Color::White);
    Text itm4Title(boldFont, L"Combo & Khuy\u1ebfn m\u00e3i", 17);
    itm4Title.setFillColor(Color::White);
    itm4Title.setPosition({leftPadX + 68.f, fY_4 + 11.f});
    window.draw(itm4Title);
    Text itm4Sub(font, L"Th\u1ef1c \u0111\u01a1n, gi\u00e1 b\u00e1n, voucher", 17);
    itm4Sub.setFillColor(Color(226, 232, 240));
    itm4Sub.setPosition({leftPadX + 68.f, fY_4 + 36.f});
    window.draw(itm4Sub);

    // Item 5: Thống kê doanh thu
    const float fY_5 = fY0 + fSpacing * 4.f;
    RoundedRectRenderer::draw(window, {leftPadX, fY_5}, {featW, featH}, 12.f, Color(255, 255, 255, 26), 1.f, Color(255, 255, 255, 42));
    RoundedRectRenderer::draw(window, {leftPadX + 12.f, fY_5 + 11.f}, {46.f, 46.f}, 10.f, Color(255, 255, 255, 36));
    drawVectorChart(window, {leftPadX + 26.f, fY_5 + 26.5f}, Color::White);
    Text itm5Title(boldFont, L"Th\u1ed1ng k\u00ea doanh thu", 17);
    itm5Title.setFillColor(Color::White);
    itm5Title.setPosition({leftPadX + 68.f, fY_5 + 11.f});
    window.draw(itm5Title);
    Text itm5Sub(font, L"KPI, bi\u1ec3u \u0111\u1ed3, b\u00e1o c\u00e1o", 17);
    itm5Sub.setFillColor(Color(226, 232, 240));
    itm5Sub.setPosition({leftPadX + 68.f, fY_5 + 36.f});
    window.draw(itm5Sub);

    // Item 6: Tài khoản quản trị
    const float fY_6 = fY0 + fSpacing * 5.f;
    RoundedRectRenderer::draw(window, {leftPadX, fY_6}, {featW, featH}, 12.f, Color(255, 255, 255, 26), 1.f, Color(255, 255, 255, 42));
    RoundedRectRenderer::draw(window, {leftPadX + 12.f, fY_6 + 11.f}, {46.f, 46.f}, 10.f, Color(255, 255, 255, 36));
    drawVectorAdminUser(window, {leftPadX + 26.f, fY_6 + 27.f}, Color::White);
    Text itm6Title(boldFont, L"T\u00e0i kho\u1ea3n qu\u1ea3n tr\u1ecb", 17);
    itm6Title.setFillColor(Color::White);
    itm6Title.setPosition({leftPadX + 68.f, fY_6 + 11.f});
    window.draw(itm6Title);
    Text itm6Sub(font, L"H\u1ed3 s\u01a1, m\u1eadt kh\u1ea9u, b\u1ea3o m\u1eadt", 17);
    itm6Sub.setFillColor(Color(226, 232, 240));
    itm6Sub.setPosition({leftPadX + 68.f, fY_6 + 36.f});
    window.draw(itm6Sub);

    // ==========================================
    // 5. RIGHT SECTION (Pure White Form - ENLARGED)
    // ==========================================
    const float formW = 550.f;
    const float formX = rightX + (rightW - formW) / 2.f; // 834.f

    // Top Badge: "CỔNG QUẢN TRỊ NỘI BỘ"
    Text topBadgeText(boldFont, L"C\u1ed4NG QU\u1ea2N TR\u1eca N\u1ed8I B\u1ed8", 14);
    topBadgeText.setFillColor(Color(8, 125, 181));
    FloatRect tbb = topBadgeText.getLocalBounds();

    const float pillY = cardY + 52.f;
    const float pillH = 30.f;
    const float padH = 14.f;
    const float iconW = 11.f;
    const float iconGap = 7.f;
    const float pillW = padH * 2.f + iconW + iconGap + tbb.size.x;
    RoundedRectRenderer::draw(window, {formX, pillY}, {pillW, pillH}, pillH / 2.f, Color(239, 246, 255), 1.f, Color(186, 230, 253));

    // Checkmark icon (centered vertically at pillCenterY)
    const float ckX = formX + padH;
    const float pillCenterY = pillY + pillH / 2.f;
    RectangleShape ck1({5.5f, 2.f});
    ck1.setFillColor(Color(8, 125, 181));
    ck1.setRotation(degrees(45.f));
    ck1.setPosition({ckX + 0.5f, pillCenterY - 1.5f});
    window.draw(ck1);

    RectangleShape ck2({9.5f, 2.f});
    ck2.setFillColor(Color(8, 125, 181));
    ck2.setRotation(degrees(-45.f));
    ck2.setPosition({ckX + 2.8f, pillCenterY + 2.2f});
    window.draw(ck2);

    topBadgeText.setPosition({
        formX + padH + iconW + iconGap - tbb.position.x,
        pillY + (pillH - tbb.size.y) / 2.f - tbb.position.y
    });
    window.draw(topBadgeText);

    // Heading: ĐĂNG NHẬP QUẢN TRỊ VIÊN
    Text formHeading(boldFont, L"\u0110\u0102NG NH\u1eacP QU\u1ea2N TR\u1eca VI\u00caN", 24);
    formHeading.setFillColor(Color(23, 32, 51)); // Dark Navy #0F172A
    formHeading.setPosition({formX, cardY + 98.f});
    window.draw(formHeading);

    // Subtitle
    Text formSub(font, L"Vui l\u00f2ng x\u00e1c th\u1ef1c t\u00e0i kho\u1ea3n \u0111\u1ec3 truy c\u1eadp b\u1ea3ng \u0111i\u1ec1u khi\u1ec3n r\u1ea1p chi\u1ebfu phim", 16);
    formSub.setFillColor(Color(100, 116, 139));
    formSub.setPosition({formX, cardY + 148.f});
    window.draw(formSub);

    // Field 1: TÀI KHOẢN QUẢN TRỊ VIÊN / MÃ ĐỊNH DANH
    Text lblEmail(boldFont, L"T\u00c0I KHO\u1ea2N QU\u1ea2N TR\u1eca VI\u00caN / M\u00c3 \u0110\u1ecaNH DANH", 16);
    lblEmail.setFillColor(Color(51, 65, 85));
    lblEmail.setPosition({formX, cardY + 194.f});
    window.draw(lblEmail);

    Color eBorder = emailActive ? Color(8, 125, 181) : Color(226, 232, 240);
    RoundedRectRenderer::draw(window, {formX, cardY + 224.f}, {formW, 52.f}, 10.f, Color(248, 250, 252), 1.2f, eBorder);
    drawVectorUser(window, {formX + 18.f, cardY + 242.f}, Color(148, 163, 184));

    if (emailInput.empty() && !emailActive) {
        Text phEmail(font, L"VD: admin_danang01 ho\u1eb7c ADM-9842", 16);
        phEmail.setFillColor(Color(148, 163, 184));
        phEmail.setPosition({formX + 48.f, cardY + 237.f});
        window.draw(phEmail);
    } else {
        Text valEmail(font, emailInput, 16);
        valEmail.setFillColor(Color(23, 32, 51));
        valEmail.setPosition({formX + 48.f, cardY + 237.f});
        window.draw(valEmail);

        if (emailActive && caretVisible) {
            FloatRect eb = valEmail.getLocalBounds();
            RectangleShape caretLine({1.8f, 22.f});
            caretLine.setFillColor(Color(8, 125, 181));
            caretLine.setPosition({formX + 50.f + (emailInput.empty() ? 0.f : eb.size.x), cardY + 239.f});
            window.draw(caretLine);
        }
    }

    // Field 2: MẬT KHẨU TRUY CẬP
    Text lblPass(boldFont, L"M\u1eacT KH\u1ea8U TRUY C\u1eacP", 16);
    lblPass.setFillColor(Color(51, 65, 85));
    lblPass.setPosition({formX, cardY + 294.f});
    window.draw(lblPass);

    Color pBorder = passActive ? Color(8, 125, 181) : Color(226, 232, 240);
    RoundedRectRenderer::draw(window, {formX, cardY + 324.f}, {formW, 52.f}, 10.f, Color(248, 250, 252), 1.2f, pBorder);
    drawVectorLock(window, {formX + 19.f, cardY + 345.f}, Color(148, 163, 184));

    if (passInput.empty() && !passActive) {
        Text phPass(font, L"Nh\u1eadp m\u1eadt kh\u1ea9u an to\u00e0n", 16);
        phPass.setFillColor(Color(148, 163, 184));
        phPass.setPosition({formX + 48.f, cardY + 337.f});
        window.draw(phPass);
    } else {
        wstring dispPass = showPassword ? passInput : bullets(passInput.size());
        Text valPass(font, dispPass, 16);
        valPass.setFillColor(Color(23, 32, 51));
        valPass.setPosition({formX + 48.f, cardY + 337.f});
        window.draw(valPass);

        if (passActive && caretVisible) {
            FloatRect pb = valPass.getLocalBounds();
            RectangleShape caretLine({1.8f, 22.f});
            caretLine.setFillColor(Color(8, 125, 181));
            caretLine.setPosition({formX + 50.f + (passInput.empty() ? 0.f : pb.size.x), cardY + 339.f});
            window.draw(caretLine);
        }
    }

    // Eye toggle button
    drawVectorEye(window, {formX + formW - 24.f, cardY + 350.f}, showPassword, eyeHovered);

    // Options Row: Checkbox "Ghi nhớ đăng nhập" & Link "Quên mật khẩu?"
    Color cbBorder = checkHovered ? Color(8, 125, 181) : Color(203, 213, 225);
    RoundedRectRenderer::draw(window, {formX + 1.f, cardY + 397.f}, {18.f, 18.f}, 4.f, Color(248, 250, 252), 1.2f, cbBorder);
    if (rememberMe) {
        RectangleShape c1({4.5f, 2.f});
        c1.setFillColor(Color(8, 125, 181));
        c1.setRotation(degrees(45.f));
        c1.setPosition({formX + 4.f, cardY + 406.f});
        window.draw(c1);

        RectangleShape c2({9.f, 2.f});
        c2.setFillColor(Color(8, 125, 181));
        c2.setRotation(degrees(-55.f));
        c2.setPosition({formX + 7.5f, cardY + 409.f});
        window.draw(c2);
    }

    Text remText(font, L"Ghi nhớ email", 16);
    remText.setFillColor(Color(71, 85, 105));
    remText.setPosition({formX + 28.f, cardY + 394.f});
    window.draw(remText);

    Text forgotText(boldFont, L"Qu\u00ean m\u1eadt kh\u1ea9u?", 16);
    if (linkForgotHovered) forgotText.setStyle(Text::Underlined);
    forgotText.setFillColor(Color(8, 125, 181));
    forgotText.setPosition({formX + formW - forgotText.getLocalBounds().size.x, cardY + 394.f});
    window.draw(forgotText);

    // Main Submit Button: ĐĂNG NHẬP QUẢN TRỊ ->
    Color btnCol = btnHovered ? Color(18, 59, 93) : Color(8, 125, 181);
    RoundedRectRenderer::draw(window, {formX, cardY + 436.f}, {formW, 54.f}, 10.f, btnCol);

    Text submitText(boldFont, L"\u0110\u0102NG NH\u1eacP QU\u1ea2N TR\u1eca", 14);
    submitText.setFillColor(Color::White);
    FloatRect stb = submitText.getLocalBounds();
    float totalBtnContentW = stb.size.x + 28.f;
    float btnContentStartX = formX + (formW - totalBtnContentW) / 2.f;
    submitText.setPosition({btnContentStartX, cardY + 452.f});
    window.draw(submitText);

    // Draw crisp vector arrow right after the button text (No missing font glyphs!)
    drawVectorArrow(window, {btnContentStartX + stb.size.x + 12.f, cardY + 463.f}, Color::White);

    // Status Message
    if (!statusMessage.empty()) {
        Text msgText(boldFont, statusMessage, 14);
        msgText.setFillColor(statusColor);
        FloatRect mb = msgText.getLocalBounds();
        msgText.setPosition({formX + (formW - mb.size.x) / 2.f, cardY + 506.f});
        window.draw(msgText);
    }

    // Divider line with "XÁC THỰC NỘI BỘ"
    const float divY = cardY + 548.f;
    RectangleShape hLine({formW, 1.f});
    hLine.setFillColor(Color(226, 232, 240));
    hLine.setPosition({formX, divY});
    window.draw(hLine);

    Text orText(boldFont, L"X\u00c1C TH\u1ef0C N\u1ed8I B\u1ed8", 14);
    orText.setFillColor(Color(148, 163, 184));
    FloatRect otb = orText.getLocalBounds();
    float otX = formX + (formW - otb.size.x) / 2.f;

    RectangleShape orMask({otb.size.x + 18.f, 18.f});
    orMask.setFillColor(Color::White);
    orMask.setPosition({otX - 9.f, divY - 9.f});
    window.draw(orMask);

    orText.setPosition({otX, divY - 7.f});
    window.draw(orText);

    // POS / Terminal Key Button
    Color posBg = posBtnHovered ? Color(241, 245, 249) : Color(248, 250, 252);
    RoundedRectRenderer::draw(window, {formX, cardY + 580.f}, {formW, 50.f}, 10.f, posBg, 1.2f, Color(226, 232, 240));
    drawVectorPos(window, {formX + 76.f, cardY + 597.f}, Color(8, 125, 181));

    Text posText(boldFont, L"\u0110\u0103ng nh\u1eadp b\u1eb1ng M\u00e3 Nh\u00e2n Vi\u00ean POS / Terminal Key", 14);
    posText.setFillColor(Color(51, 65, 85));
    posText.setPosition({formX + 104.f, cardY + 595.f});
    window.draw(posText);

    // Register Link Row: Chưa có tài khoản quản trị? Đăng ký Admin mới  →
    Text regPrefix(font, L"Ch\u01b0a c\u00f3 t\u00e0i kho\u1ea3n qu\u1ea3n tr\u1ecb? ", 16);
    regPrefix.setFillColor(Color(100, 116, 139));

    Text regLink(boldFont, L"\u0110\u0103ng k\u00fd Admin m\u1edbi \u2192", 16);
    if (linkCreateHovered) regLink.setStyle(Text::Underlined);
    regLink.setFillColor(Color(8, 125, 181));

    float fullRegW = regPrefix.getLocalBounds().size.x + regLink.getLocalBounds().size.x;
    float regStartX = formX + (formW - fullRegW) / 2.f;
    regPrefix.setPosition({regStartX, cardY + 662.f});
    regLink.setPosition({regStartX + regPrefix.getLocalBounds().size.x, cardY + 662.f});
    window.draw(regPrefix);
    window.draw(regLink);

    // 6. Bottom Footer Bar
    Color footCol = bgSprite ? Color(226, 232, 240) : Color(100, 116, 139);
    Text footLeft(font, L"\u00a9 2026 PBL2 \u2013 B\u1ed9 m\u00f4n \u0110\u1ed3 \u00e1n L\u1eadp tr\u00ecnh t\u00ednh to\u00e1n", 14);
    footLeft.setFillColor(footCol);
    footLeft.setPosition({cardX, H - 32.f});
    window.draw(footLeft);

    Text footRight(font, L"\u0110i\u1ec1u kho\u1ea3n d\u1ecbch v\u1ee5   \u2022   Tr\u1ee3 gi\u00fap k\u1ef9 thu\u1eadt", 14);
    footRight.setFillColor(footCol);
    FloatRect frb = footRight.getLocalBounds();
    footRight.setPosition({cardX + cardW - frb.size.x, H - 32.f});
    window.draw(footRight);

    // ==========================================
    // 7. FORGOT PASSWORD MODAL (if open)
    // ==========================================
    if (isForgotMode) {
        RectangleShape fOverlay({W, H});
        fOverlay.setFillColor(Color(15, 23, 42, 140));
        window.draw(fOverlay);

        const float fCardW = 560.f;
        const float fCardH = 400.f;
        const float fCardX = (W - fCardW) / 2.f;
        const float fCardY = (H - fCardH) / 2.f;

        RoundedRectRenderer::draw(window, {fCardX - 3.f, fCardY + 3.f}, {fCardW + 6.f, fCardH + 6.f}, 18.f, Color(0, 0, 0, 30));
        RoundedRectRenderer::draw(window, {fCardX, fCardY}, {fCardW, fCardH}, 16.f, Color::White, 1.f, Color(226, 232, 240));

        Text fTitle(boldFont, L"QU\u00caN M\u1eacT KH\u1ea8U ADMIN", 24);
        fTitle.setFillColor(Color(23, 32, 51));
        fTitle.setPosition({fCardX + 40.f, fCardY + 32.f});
        window.draw(fTitle);

        Text fSub(font, L"Nhập email, SĐT đã đăng ký của tài khoản và mật khẩu mới.", 16);
        fSub.setFillColor(Color(100, 116, 139));
        fSub.setPosition({fCardX + 40.f, fCardY + 66.f});
        window.draw(fSub);

        auto drawField = [&](float yOff, bool active, const wstring& value, const wstring& placeholder, bool secret) {
            Color border = active ? Color(8, 125, 181) : Color(203, 213, 225);
            RoundedRectRenderer::draw(window, {fCardX + 40.f, fCardY + yOff}, {480.f, 44.f}, 8.f, Color(248, 250, 252), 1.2f, border);
            Text t(font, value.empty() ? placeholder : (secret ? bullets(value.size()) : value), 16);
            t.setFillColor(value.empty() ? Color(148, 163, 184) : Color(23, 32, 51));
            t.setPosition({fCardX + 54.f, fCardY + yOff + 10.f});
            window.draw(t);
        };
        drawField(100.f, forgotEmailActive, forgotEmailInput, L"Email quản trị viên", false);
        drawField(156.f, forgotPhoneActive, forgotPhoneInput, L"Số điện thoại đã đăng ký", false);
        drawField(212.f, forgotPassActive, forgotPassInput, L"Mật khẩu mới (tối thiểu 8 ký tự)", true);
        // Status message
        if (!forgotMsg.empty()) {
            Text fMsgDisplay(boldFont, forgotMsg, 14);
            fMsgDisplay.setFillColor(forgotMsgColor);
            fMsgDisplay.setPosition({fCardX + 40.f, fCardY + 268.f});
            window.draw(fMsgDisplay);
        }

        // Buttons
        Color fCloseBg = forgotCloseHovered ? Color(203, 213, 225) : Color(226, 232, 240);
        RoundedRectRenderer::draw(window, {fCardX + 40.f, fCardY + 306.f}, {230.f, 46.f}, 8.f, fCloseBg);
        Text fCloseText(boldFont, L"\u0110\u00f3ng", 14);
        fCloseText.setFillColor(Color(51, 65, 85));
        FloatRect ctb = fCloseText.getLocalBounds();
        fCloseText.setPosition({fCardX + 40.f + (230.f - ctb.size.x) / 2.f, fCardY + 319.f});
        window.draw(fCloseText);

        Color fSubBg = forgotBtnHovered ? Color(18, 59, 93) : Color(8, 125, 181);
        RoundedRectRenderer::draw(window, {fCardX + 290.f, fCardY + 306.f}, {230.f, 46.f}, 8.f, fSubBg);
        Text fSubText(boldFont, L"\u0110\u1eb7t l\u1ea1i MK", 14);
        fSubText.setFillColor(Color::White);
        FloatRect stb2 = fSubText.getLocalBounds();
        fSubText.setPosition({fCardX + 290.f + (230.f - stb2.size.x) / 2.f, fCardY + 319.f});
        window.draw(fSubText);
    }
}

void LoginScreen::submitForgot() {
    string fEmail = loginUtf8(forgotEmailInput);
    string fPhone = loginUtf8(forgotPhoneInput);
    string fPass = loginUtf8(forgotPassInput);
    forgotMsgColor = Color(220, 38, 38);
    switch (auth.resetPassword(fEmail, fPhone, fPass)) {
        case AuthService::ResetResult::Ok:
            forgotMsgColor = Color(21, 128, 61);
            forgotMsg = L"Đặt lại mật khẩu thành công! Vui lòng đăng nhập.";
            forgotPhoneInput.clear();
            forgotPassInput.clear();
            break;
        case AuthService::ResetResult::MissingInput:
            forgotMsg = L"Vui lòng nhập đầy đủ thông tin.";
            break;
        case AuthService::ResetResult::WeakPassword:
            forgotMsg = L"Mật khẩu mới cần tối thiểu 8 ký tự gồm chữ hoa, chữ thường, số.";
            break;
        case AuthService::ResetResult::VerificationFailed:
            forgotMsg = L"Email hoặc số điện thoại xác minh không đúng.";
            break;
        case AuthService::ResetResult::SaveFailed:
            forgotMsg = L"Không thể lưu mật khẩu mới (lỗi ghi dữ liệu).";
            break;
    }
}