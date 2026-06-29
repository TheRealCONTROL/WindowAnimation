
class Window(object):
	def NoneMethod(cls):
		pass

	NoneMethod = classmethod(NoneMethod)
	
	[...]
	[...]
	[...]
	[...]

	# -- Under this 
	def IsIn(self):
		return wndMgr.IsIn(self.hWnd)


	# -- Add this 
	def AnimationType(self, anim):
		wndMgr.AnimationType(self.hWnd, anim)
		