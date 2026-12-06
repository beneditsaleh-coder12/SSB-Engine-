#pragma once
#include "Widget.h"
#include <algorithm>
#include <functional>
#include <string>
namespace SSB::UI {
class STextBlock final : public SWidget {
public:
    explicit STextBlock(std::string text={},float size=14.0f):m_Text(std::move(text)),m_FontSize(size){}
    void SetText(std::string text){m_Text=std::move(text);}
    [[nodiscard]] const std::string& GetText()const noexcept{return m_Text;}
    [[nodiscard]] Vec2 DesiredSize()const override;
protected:void OnPaint(DrawList&,const Theme&)const override;
private:std::string m_Text;float m_FontSize;
};
class SButton final : public SWidget {
public:
    using Callback=std::function<void()>;
    explicit SButton(std::string label={},Callback callback={}):m_Label(std::move(label)),m_Callback(std::move(callback)){}
    void SetLabel(std::string label){m_Label=std::move(label);}
    void SetOnClick(Callback callback){m_Callback=std::move(callback);}
    [[nodiscard]] Vec2 DesiredSize()const override{return {180,36};}
protected:void OnPaint(DrawList&,const Theme&)const override;bool OnEvent(const Event&)override;
private:std::string m_Label;Callback m_Callback;
};
class SCheckBox final : public SWidget {
public:
    using Callback=std::function<void(bool)>;
    explicit SCheckBox(std::string label={},bool checked=false):m_Label(std::move(label)),m_Checked(checked){}
    void SetChecked(bool checked){m_Checked=checked;if(m_Callback)m_Callback(m_Checked);}
    [[nodiscard]] bool IsChecked()const noexcept{return m_Checked;}
    void SetOnChanged(Callback callback){m_Callback=std::move(callback);}
    [[nodiscard]] Vec2 DesiredSize()const override{return {220,30};}
protected:void OnPaint(DrawList&,const Theme&)const override;bool OnEvent(const Event&)override;
private:std::string m_Label;bool m_Checked=false,m_Armed=false;Callback m_Callback;
};
class SSlider final : public SWidget {
public:
    using Callback=std::function<void(float)>;
    SSlider(std::string label={},float value=0.0f,float minimum=0.0f,float maximum=1.0f);
    void SetValue(float value);
    [[nodiscard]] float GetValue()const noexcept{return m_Value;}
    void SetOnChanged(Callback callback){m_Callback=std::move(callback);}
    [[nodiscard]] Vec2 DesiredSize()const override{return {240,42};}
protected:void OnPaint(DrawList&,const Theme&)const override;bool OnEvent(const Event&)override;
private:void UpdateFromPointer(float x);std::string m_Label;float m_Value=0,m_Minimum=0,m_Maximum=1;bool m_Dragging=false;Callback m_Callback;
};
class SProgressBar final : public SWidget {
public:
    explicit SProgressBar(float progress=0.0f):m_Progress(progress){SetProgress(progress);}
    void SetProgress(float progress)noexcept;
    [[nodiscard]] float GetProgress()const noexcept{return m_Progress;}
    [[nodiscard]] Vec2 DesiredSize()const override{return {220,16};}
protected:void OnPaint(DrawList&,const Theme&)const override;
private:float m_Progress=0.0f;
};
class SComboBox final : public SWidget {
public:
    using Callback=std::function<void(std::size_t)>;
    void SetOptions(std::vector<std::string> options);
    void SetSelectedIndex(std::size_t index);
    [[nodiscard]] std::size_t GetSelectedIndex()const noexcept{return m_Selected;}
    [[nodiscard]] const std::string& GetSelectedOption()const noexcept;
    void SetOnChanged(Callback callback){m_Callback=std::move(callback);}
    [[nodiscard]] Vec2 DesiredSize()const override{return {220,36};}
protected:void OnPaint(DrawList&,const Theme&)const override;bool OnEvent(const Event&)override;
private:std::vector<std::string> m_Options;std::size_t m_Selected=0;Callback m_Callback;
};
class SEditableTextBox final : public SWidget {
public:
    explicit SEditableTextBox(std::string value={}):m_Value(std::move(value)){}
    void SetHint(std::string hint){m_Hint=std::move(hint);}
    void SetValue(std::string value){m_Value=std::move(value);}
    [[nodiscard]] const std::string& GetValue()const noexcept{return m_Value;}
    [[nodiscard]] Vec2 DesiredSize()const override{return {240,36};}
protected:void OnPaint(DrawList&,const Theme&)const override;bool OnEvent(const Event&)override;
private:std::string m_Value,m_Hint="Type here";bool m_Focused=false;
};
class SBorder : public SWidget {
public:
    explicit SBorder(Color background={0.12f,0.13f,0.16f,1},float padding=8):m_Background(background),m_Padding(padding){}
    void SetContent(std::shared_ptr<SWidget> child){ClearChildren();AddChild(std::move(child));}
protected:void OnArrange()override;void OnPaint(DrawList&,const Theme&)const override;
private:Color m_Background;float m_Padding;
};
class SVerticalBox : public SWidget {
public:
    void AddSlot(std::shared_ptr<SWidget> widget,float fill=0){AddChild(std::move(widget));m_Fill.push_back(fill>0?fill:0);}
    void SetSpacing(float spacing)noexcept{m_Spacing=spacing>0?spacing:0;}
protected:void OnArrange()override;
private:std::vector<float> m_Fill;float m_Spacing=6;
};
class SHorizontalBox : public SWidget {
public:
    void AddSlot(std::shared_ptr<SWidget> widget,float fill=0){AddChild(std::move(widget));m_Fill.push_back(fill>0?fill:0);}
    void SetSpacing(float spacing)noexcept{m_Spacing=spacing>0?spacing:0;}
protected:void OnArrange()override;
private:std::vector<float> m_Fill;float m_Spacing=6;
};
class SWindow final : public SWidget {
public:
    explicit SWindow(std::string title={}):m_Title(std::move(title)){}
    void SetTitle(std::string title){m_Title=std::move(title);}
    void SetDesiredSize(Vec2 size){m_DesiredSize={std::max(1.0f,size.X),std::max(1.0f,size.Y)};}
    void SetContent(std::shared_ptr<SWidget> child){ClearChildren();AddChild(std::move(child));}
    [[nodiscard]] Vec2 DesiredSize()const override{return m_DesiredSize;}
protected:void OnArrange()override;void OnPaint(DrawList&,const Theme&)const override;
private:std::string m_Title;Vec2 m_DesiredSize{720,480};
};
}
