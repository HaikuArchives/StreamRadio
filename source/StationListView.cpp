/*
 * Copyright (C) 2017 Kai Niessen <kai.niessen@online.de>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "StationListView.h"
#include "MainWindow.h"

#include <Application.h>
#include <Catalog.h>
#include <ControlLook.h>
#include <IconUtils.h>
#include <LayoutBuilder.h>
#include <PopUpMenu.h>
#include <Resources.h>
#include <TranslationUtils.h>
#include <cstdio>

#include "StreamPlayer.h"
#include "Utils.h"


#define SLV_INSET 2
#define SLV_PADDING 6

#undef B_TRANSLATION_CONTEXT
#define B_TRANSLATION_CONTEXT "StationList"


PopUpMenu::PopUpMenu(const char* name, BMessenger target)
	: BPopUpMenu(name, false, false),
	  fTarget(target)
{
	SetAsyncAutoDestruct(true);
}


PopUpMenu::~PopUpMenu()
{
	fTarget.SendMessage(MSG_POPUP_CLOSED);
}


StationListViewItem::StationListViewItem(Station* station)
	: BListItem(0, true),
	  fPlayer(NULL),
	  fStation(station),
	  fList(NULL)
{
	BFont font(be_plain_font);
	fItemHeight = ceilf(font.Size() * 4);

	SetHeight(fItemHeight);
}


StationListViewItem::~StationListViewItem()
{
	if (fPlayer != NULL) {
		fPlayer->Stop();
		delete fPlayer;
	}
	delete fStation;
}


StreamPlayer::PlayState
StationListViewItem::State()
{
	return (fPlayer != NULL)					? fPlayer->State()
		   : fStation->Flags(STATION_URI_VALID) ? StreamPlayer::Stopped
												: StreamPlayer::InActive;
}


void
StationListViewItem::DrawItem(BView* owner, BRect frame, bool complete)
{
	StationListView* ownerList = dynamic_cast<StationListView*>(owner);
	int32 index = 0;
	if (ownerList != nullptr)  // it's not a dragged item
		index = ownerList->IndexOf(this);

	rgb_color theme = ui_color(B_LIST_BACKGROUND_COLOR);
	float tint = theme.IsDark() ? 0.91 : 1.09;
	rgb_color background = IsSelected()
							   ? ui_color(B_LIST_SELECTED_BACKGROUND_COLOR)
							   : ((index % 2) ? tint_color(ui_color(B_LIST_BACKGROUND_COLOR), tint)
											  : ui_color(B_LIST_BACKGROUND_COLOR));

	owner->SetHighColor(background);
	owner->FillRect(frame);

	owner->SetHighColor(tint_color(background, tint * tint));
	owner->StrokeLine(frame.LeftBottom(), frame.RightBottom());

	owner->SetHighColor(
		ui_color(IsSelected() ? B_LIST_SELECTED_ITEM_TEXT_COLOR : B_LIST_ITEM_TEXT_COLOR));
	owner->SetLowColor(background);

	BRect target(SLV_INSET, SLV_INSET, fItemHeight - 2 * SLV_INSET, fItemHeight - 2 * SLV_INSET);
	target.OffsetBy(frame.LeftTop());

	if (fStation->Logo() != NULL) {
		BRect bounds = fStation->Logo()->Bounds();
		be_control_look->DrawBorder(owner, target, bounds, owner->HighColor(), B_PLAIN_BORDER);
		owner->DrawBitmap(fStation->Logo(), bounds, target, B_FILTER_BITMAP_BILINEAR);
	}

	BFont font(be_plain_font);
	font_height fontHeight;
	font.GetHeight(&fontHeight);
	float baseline = SLV_INSET + fontHeight.ascent + fontHeight.leading;

	owner->SetFont(be_bold_font);
	owner->SetFontSize(font.Size());
	owner->DrawString(fStation->Name()->String(),
		frame.LeftTop() + BPoint(fItemHeight - SLV_INSET + SLV_PADDING, SLV_INSET + baseline));

	owner->SetFont(be_plain_font);
	owner->SetFontSize(ceilf(font.Size() * 0.8));
	owner->GetFontHeight(&fontHeight);
	baseline += fontHeight.ascent + fontHeight.descent + fontHeight.leading;
	owner->DrawString(fStation->Source().UrlString(),
		frame.LeftTop() + BPoint(fItemHeight - SLV_INSET + SLV_PADDING, baseline));
	baseline += fontHeight.ascent + fontHeight.descent + fontHeight.leading;

	BString info;
	info.SetToFormat(
		B_TRANSLATE_COMMENT("%i kbps", "kilobits per second"), fStation->BitRate() / 1000);

	if (fStation->Mime()->Type() != NULL)
		info << " | " << fStation->Mime()->Type();

	owner->DrawString(
		info, frame.LeftTop() + BPoint(fItemHeight - SLV_INSET + SLV_PADDING, baseline));

	if (ownerList != nullptr && ownerList->CanPlay() && fStation->Flags(STATION_URI_VALID)) {
		BBitmap* bnBitmap = _GetButtonBitmap(State());
		if (bnBitmap != NULL) {
			owner->PushState();
			owner->SetDrawingMode(B_OP_OVER);
			owner->SetBlendingMode(B_PIXEL_ALPHA, B_ALPHA_OVERLAY);
			owner->DrawBitmap(bnBitmap, bnBitmap->Bounds(), target);
			owner->PopState();
		}
	}
}


void
StationListViewItem::DrawBufferFillBar(BView* owner, BRect frame)
{
	if (State() == StreamPlayer::Playing || State() == StreamPlayer::Buffering) {
		frame.bottom -= SLV_INSET;
		frame.left = fItemHeight - SLV_INSET + SLV_PADDING;
		frame.top = frame.bottom - 5;
		frame.right -= SLV_PADDING;

		owner->SetHighColor(tint_color(ui_color(B_MENU_BACKGROUND_COLOR), B_LIGHTEN_2_TINT));
		owner->FillRect(frame);
		owner->SetHighColor(200, 30, 0);

		frame.right = frame.left + frame.Width() * fFillRatio;
		owner->FillRect(frame);
	}
}


void
StationListViewItem::Update(BView* owner, const BFont* font)
{
	SetHeight(fItemHeight);
}


void
StationListViewItem::StateChanged(StreamPlayer::PlayState newState)
{
	if (fList != NULL && fList->LockLooperWithTimeout(0) == B_OK) {
		fList->InvalidateItem(fList->IndexOf(this));
		fList->UnlockLooper();
	}
}


BBitmap* StationListViewItem::sButtonBitmap[3] = {NULL, NULL, NULL};


BBitmap*
StationListViewItem::_GetButtonBitmap(StreamPlayer::PlayState state)
{
	if (state < 0)
		return NULL;

	if (sButtonBitmap[state] == NULL)
		sButtonBitmap[state] = Utils::ResourceBitmap(RES_BN_STOPPED + state, fItemHeight);

	return sButtonBitmap[state];
}


void
StationListViewItem::SetFillRatio(float fillRatio)
{
	fFillRatio = fillRatio;
	if (fList->LockLooperWithTimeout(0) == B_OK) {
		BRect frame = fList->ItemFrame(fList->IndexOf(this));
		DrawBufferFillBar(fList, frame);
		fList->UnlockLooper();
	}
}


StationListView::StationListView(bool canPlay)
	: BListView("Stations", B_SINGLE_SELECTION_LIST),
	  fShowingPopUpMenu(false),
	  fPlayMsg(NULL),
	  fCanPlay(canPlay)
{
	SetResizingMode(B_FOLLOW_ALL_SIDES);
	BFont font(be_plain_font);
	float height = ceilf(font.Size() * 4);
	SetExplicitMinSize(BSize(B_SIZE_UNSET, 3 * height));
}


StationListView::~StationListView()
{
	delete fPlayMsg;
	MakeEmpty();
}


void
StationListView::Draw(BRect rect)
{
	BListView::Draw(rect);

	if (fDropRect.IsValid()) {
		SetHighColor(255, 0, 0, 255);
		StrokeRect(fDropRect);
	}
}


bool
StationListView::InitiateDrag(BPoint point, int32 dragIndex, bool wasSelected)
{
	// No drag&drop in "Find station" window
	if (!CanPlay())
		return false;

	BPoint pt;
	uint32 buttons;
	GetMouse(&pt, &buttons);

	if ((buttons & B_SECONDARY_MOUSE_BUTTON) != 0)
		return false;

	StationListViewItem* sItem = dynamic_cast<StationListViewItem*>(ItemAt(dragIndex));

	BMessage message;
	message.what = MSG_STATION_ORDER;
	message.AddInt32("index", dragIndex);

	BRect dragRect(0.0f, 0.0f, Bounds().Width(), sItem->Height());
	BBitmap* dragBitmap = new BBitmap(dragRect, B_RGB32, true);
	if (dragBitmap->IsValid()) {
		BView* view = new BView(dragBitmap->Bounds(), "dragview", B_FOLLOW_NONE, B_WILL_DRAW);
		dragBitmap->AddChild(view);
		dragBitmap->Lock();
		sItem->DrawItem(view, dragRect, true);
		view->SetHighColor(0, 0, 0, 255);
		view->StrokeRect(view->Bounds());
		view->Sync();

		dragBitmap->Unlock();
	} else {
		delete dragBitmap;
		dragBitmap = NULL;
	}

	if (dragBitmap != NULL)
		DragMessage(&message, dragBitmap, B_OP_ALPHA, BPoint(0.0, 0.0));
	else
		DragMessage(&message, dragRect.OffsetToCopy(point), this);

	return true;
}


void
StationListView::MessageReceived(BMessage* message)
{
	switch (message->what) {
		case MSG_STATION_ORDER:
		{
			int32 origIndex;
			int32 dropIndex;
			BPoint dropPoint;

			origIndex = message->GetInt32("index", CountItems() - 1);
			dropPoint = message->DropPoint();
			dropIndex = IndexOf(ConvertFromScreen(dropPoint));
			if (dropIndex > origIndex)
				dropIndex--;
			if (dropIndex < 0)
				dropIndex = CountItems() - 1;  // move to bottom

			MoveItem(origIndex, dropIndex);
			Select(dropIndex);
			break;
		}
		case MSG_POPUP_CLOSED:
		{
			fShowingPopUpMenu = false;
			break;
		}
		default:
			BView::MessageReceived(message);
			break;
	}
}


void
StationListView::MouseDown(BPoint where)
{
	BRect bounds(Bounds());
	BRect itemFrame = ItemFrame(CountItems() - 1);
	bounds.top = itemFrame.bottom;
	if (bounds.Contains(where))
		return;

	uint32 buttons = 0;
	if (Window() != NULL && Window()->CurrentMessage() != NULL)
		buttons = Window()->CurrentMessage()->FindInt32("buttons");

	if ((buttons & B_SECONDARY_MOUSE_BUTTON) != 0) {
		Select(IndexOf(where));
		_ShowPopUpMenu(where);
		return;
	}

	fWhereDown = where;
	BListView::MouseDown(where);
}


void
StationListView::MouseUp(BPoint where)
{
	fWhereDown -= where;
	if (fWhereDown.x * fWhereDown.x + fWhereDown.y * fWhereDown.y < 5 && fPlayMsg != NULL) {
		int stationIndex = IndexOf(where);
		if (stationIndex >= 0) {
			BRect playFrame = ItemFrame(stationIndex);
			float height = ItemAt(stationIndex)->Height();
			playFrame.InsetBy(SLV_INSET, SLV_INSET);
			playFrame.right = playFrame.left + height / 2;
			playFrame.top = playFrame.bottom - height / 2;

			if (playFrame.Contains(where)) {
				BMessage* clone = new BMessage(fPlayMsg->what);
				clone->AddInt32("index", stationIndex);
				InvokeNotify(clone);
			}
		}
	}

	fDropRect = BRect(-1, -1, -1, -1);
	fWhereDown = BPoint(-1, -1);
	BListView::MouseUp(where);
}


void
StationListView::MouseMoved(BPoint where, uint32 transit, const BMessage* dragMessage)
{
	if (dragMessage != NULL) {
		switch (transit) {
			case B_ENTERED_VIEW:
			case B_INSIDE_VIEW:
			{
				int32 index = IndexOf(where);
				if (index < 0)
					index = CountItems();
				fDropRect = ItemFrame(index);
				if (fDropRect.IsValid()) {
					fDropRect.top = fDropRect.top - 1;
					fDropRect.bottom = fDropRect.top + 1;
				} else {
					fDropRect = ItemFrame(index - 1);
					if (fDropRect.IsValid())
						fDropRect.top = fDropRect.bottom - 1;
					else {
						// empty view, show indicator at top
						fDropRect = Bounds();
						fDropRect.bottom = fDropRect.top + 1;
					}
				}
				Invalidate();
				break;
			}
			case B_EXITED_VIEW:
			{
				fDropRect = BRect(-1, -1, -1, -1);
				Invalidate();
				break;
			}
		}
	}
	BListView::MouseMoved(where, transit, dragMessage);
}


void
StationListView::Sync(StationsList* stations)
{
	LockLooper();

	for (int32 i = CountItems() - 1; i >= 0; i--) {
		StationListViewItem* stationItem = (StationListViewItem*)ItemAt(i);
		if (!stations->HasItem(stationItem->GetStation())) {
			RemoveItem(i);
			delete stationItem;
		}
	}

	for (int32 i = 0; i < stations->CountItems(); i++) {
		Station* station = stations->ItemAt(i);
		if (Item(station) == NULL)
			AddItem(station);
	}
	stations->SortItems();
	Invalidate();

	UnlockLooper();
}


bool
StationListView::AddItem(StationListViewItem* item)
{
	item->fList = this;
	return BListView::AddItem(item);
}


bool
StationListView::AddItem(Station* station)
{
	return AddItem(new StationListViewItem(station));
}


void
StationListView::MakeEmpty()
{
	for (int32 i = CountItems() - 1; i >= 0; i--) {
		StationListViewItem* stationItem = (StationListViewItem*)ItemAt(i);
		RemoveItem(i);
		delete stationItem;
	}
	BListView::MakeEmpty();
}


int32
StationListView::StationIndex(Station* station)
{
	for (int32 i = 0; i < CountItems(); i++) {
		if (((StationListViewItem*)ItemAt(i))->GetStation() == station)
			return i;
	}

	return -1;
}


StationListViewItem*
StationListView::Item(Station* station)
{
	for (int32 i = 0; i < CountItems(); i++) {
		StationListViewItem* stationItem = (StationListViewItem*)ItemAt(i);
		if (stationItem->GetStation() == station)
			return stationItem;
	}

	return NULL;
}


StationListViewItem*
StationListView::ItemAt(int32 index)
{
	return (StationListViewItem*)BListView::ItemAt(index);
}


Station*
StationListView::StationAt(int32 index)
{
	StationListViewItem* item = ItemAt(index);
	return (item != NULL) ? item->GetStation() : NULL;
}


void
StationListView::SelectItem(StationListViewItem* item)
{
	int32 index = IndexOf(item);
	Select(index);
	ScrollToSelection();
}


void
StationListView::SetPlayMessage(BMessage* fPlayMsg)
{
	delete this->fPlayMsg;
	this->fPlayMsg = fPlayMsg;
}


#undef B_TRANSLATION_CONTEXT
#define B_TRANSLATION_CONTEXT "MainWindow"


void
StationListView::_ShowPopUpMenu(BPoint where)
{
	if (fShowingPopUpMenu || !CanPlay())
		return;

	BString itemLabel;
	int32 index = IndexOf(where);
	StationListViewItem* stationItem = (StationListViewItem*)ItemAt(index);
	if (stationItem->State() == StreamPlayer::Playing
		|| stationItem->State() == StreamPlayer::Buffering)
		itemLabel = B_TRANSLATE("Stop");
	else
		itemLabel = B_TRANSLATE("Play");

	BMessage* message = new BMessage(MSG_INVOKE_STATION);
	message->AddInt32("index", index);

	PopUpMenu* menu = new PopUpMenu("PopUpMenu", this);
	BLayoutBuilder::Menu<>(menu)
		.AddItem(itemLabel, message)
		.AddItem(B_TRANSLATE("Choose logo" B_UTF8_ELLIPSIS), MSG_LOGO_PANEL)
		.AddItem(B_TRANSLATE("Check station"), MSG_CHECK)
		.AddSeparator()
		.AddItem(B_TRANSLATE("Remove station"), MSG_REMOVE, B_DELETE, B_NO_COMMAND_KEY)
		.End();

	menu->SetTargetForItems(Looper());
	menu->Go(ConvertToScreen(where), true, true, true);
	fShowingPopUpMenu = true;
}
