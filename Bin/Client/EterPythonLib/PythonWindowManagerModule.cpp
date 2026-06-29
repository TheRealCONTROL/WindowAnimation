

PyObject * wndMgrAddFlag(PyObject * poSelf, PyObject * poArgs)
{
	UI::CWindow * pWin;
	if (!PyTuple_GetWindow(poArgs, 0, &pWin))
		return Py_BuildException();

	char * pszFlag;
	if (!PyTuple_GetString(poArgs, 1, &pszFlag))
		return Py_BuildException();

	if (pszFlag && *pszFlag)
	{
		[...]
		
		else if (!stricmp(pszFlag, "ltr"))
			pWin->RemoveFlag(UI::CWindow::FLAG_RTL);
		
		 // -- Add this 
		else if (!stricmp(pszFlag, "animate"))
			pWin->AddFlag(UI::CWindow::FLAG_ANIMATED_BOARD);
		
		[...]
	}

	return Py_BuildNone();
}

 // -- Add this
PyObject* wndMgrAnimationType(PyObject* poSelf, PyObject* poArgs)
{
	UI::CWindow* pWin;
	char* animName;

	if (!PyTuple_GetWindow(poArgs, 0, &pWin))
		return Py_BuildException();

	if (!PyTuple_GetString(poArgs, 1, &animName))
		return Py_BuildException();

	if (!pWin || !animName || !*animName)
		return Py_BuildNone();

	if (!pWin->IsFlag(UI::CWindow::FLAG_ANIMATED_BOARD))
		pWin->AddFlag(UI::CWindow::FLAG_ANIMATED_BOARD);

	pWin->SetAnimationType(animName);

	return Py_BuildNone();
}
// -------




		 // -- Add this 
		{ "AnimationType",		wndMgrAnimationType,		METH_VARARGS },