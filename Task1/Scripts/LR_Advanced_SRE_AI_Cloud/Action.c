Action()
{

	web_set_sockets_option("SSL_VERSION", "AUTO");

	web_url("jpetstore", 
		"URL=http://localhost:8080/jpetstore", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=text/html", 
		"Referer=", 
		"Snapshot=t266.inf", 
		"Mode=HTML", 
		EXTRARES, 
		"Url=/favicon.ico", "Referer=http://localhost:8080/jpetstore/", ENDITEM, 
		LAST);

/*Correlation comment - Do not change!  Original value='52C5C5DECC2CD2F6DB13CC6BF1BDAF75' Name ='jsessionid' Type ='RecordReplay'*/
	web_reg_save_param_regexp(
		"ParamName=jsessionid",
		"RegExp=JSESSIONID=(\\w+);",
		SEARCH_FILTERS,
		"Scope=Cookies",
		"RequestUrl=*/Catalog.action*",
		LAST);

	web_url("Enter the Store", 
		"URL=http://localhost:8080/jpetstore/actions/Catalog.action", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=text/html", 
		"Referer=http://localhost:8080/jpetstore/", 
		"Snapshot=t267.inf", 
		"Mode=HTML", 
		LAST);

	lr_think_time(11);

	lr_start_transaction("T01_Login");

/*Correlation comment - Do not change!  Original value='CUvgqg_qXOvBpEu1t2YsJjdqYX5a0A9mOedPCUmvgNq1qLk7o970KAEWt03CIkQbu3TW0hWSBaAC2C0lXBXG6_HMAFcbHI2v9Pe9mJYrje0=' Name ='_sourcePage' Type ='ResponseBased'*/
	web_reg_save_param_attrib(
		"ParamName=_sourcePage",
		"TagName=input",
		"Extract=value",
		"Name=_sourcePage",
		"Type=hidden",
		SEARCH_FILTERS,
		"IgnoreRedirections=No",
		LAST);

/*Correlation comment - Do not change!  Original value='9W4QyOXXu-aIxTGG-hQwgpI607NOhbb_v0vrwyyQp2u72f9Q5eLJbWAOHLjglYYJ' Name ='__fp' Type ='ResponseBased'*/
	web_reg_save_param_attrib(
		"ParamName=__fp",
		"TagName=input",
		"Extract=value",
		"Name=__fp",
		"Type=hidden",
		SEARCH_FILTERS,
		"IgnoreRedirections=No",
		LAST);

	web_url("Sign In",
		"URL=http://localhost:8080/jpetstore/actions/Account.action;jsessionid={jsessionid}?signonForm=",
		"TargetFrame=",
		"Resource=0",
		"RecContentType=text/html",
		"Referer=http://localhost:8080/jpetstore/actions/Catalog.action",
		"Snapshot=t268.inf",
		"Mode=HTML",
		LAST);

	web_reg_find("Text=Welcome", 
		LAST);

	web_reg_find("Text=Saltwater", 
		LAST);

/*Correlation comment - Do not change!  Original value='sePx1Xi5RCwPUGo-jR-YcK79JSQnDEwawWa2R-n5_481Qr172Vy8Uf8kpaGCKLoHPpn0aBLomGDmQ3aZSEEbBnxMTvewj0Mj' Name ='_sourcePage_1' Type ='ResponseBased'*/
	web_reg_save_param_attrib(
		"ParamName=_sourcePage_1",
		"TagName=input",
		"Extract=value",
		"Name=_sourcePage",
		"Type=hidden",
		SEARCH_FILTERS,
		"IgnoreRedirections=Yes",
		"RequestUrl=*/Catalog.action*",
		LAST);

/*Correlation comment - Do not change!  Original value='GH7FhIc8gr2GgPiLdzQiSMY1APXzhrm0xbtxwOk5L6uSXPNUCwpY28cz2UEMasaG' Name ='__fp_1' Type ='ResponseBased'*/
	web_reg_save_param_attrib(
		"ParamName=__fp_1",
		"TagName=input",
		"Extract=value",
		"Name=__fp",
		"Type=hidden",
		SEARCH_FILTERS,
		"IgnoreRedirections=Yes",
		"RequestUrl=*/Catalog.action*",
		LAST);

	web_submit_data("Account.action",
		"Action=http://localhost:8080/jpetstore/actions/Account.action",
		"Method=POST",
		"TargetFrame=",
		"RecContentType=text/html",
		"Referer=http://localhost:8080/jpetstore/actions/Account.action;jsessionid={jsessionid}?signonForm=",
		"Snapshot=t269.inf",
		"Mode=HTML",
		ITEMDATA,
		"Name=username", "Value={username}", ENDITEM,
		"Name=password", "Value={password}", ENDITEM,
		"Name=signon", "Value=Login", ENDITEM,
		"Name=_sourcePage", "Value={_sourcePage}", ENDITEM,
		"Name=__fp", "Value={__fp}", ENDITEM,
		LAST);
	check_response_error("T01_Login");
	lr_end_transaction("T01_Login",LR_AUTO);

	lr_think_time(25);

	
	lr_think_time(14);

	lr_start_transaction("T02_Search");

/*Correlation comment - Do not change!  Original value='FI-FW-02' Name ='productId' Type ='ResponseBased'*/
	web_reg_save_param_regexp(
		"ParamName=productId",
		"RegExp=productId=(.*?)\"><image\\ src",
		SEARCH_FILTERS,
		"Scope=Body",
		"IgnoreRedirections=No",
		"RequestUrl=*/Catalog.action*",
		LAST);

	web_submit_data("Catalog.action",
		"Action=http://localhost:8080/jpetstore/actions/Catalog.action",
		"Method=POST",
		"TargetFrame=",
		"RecContentType=text/html",
		"Referer=http://localhost:8080/jpetstore/actions/Catalog.action",
		"Snapshot=t271.inf",
		"Mode=HTML",
		ITEMDATA,
		"Name=keyword", "Value=fish", ENDITEM,
		"Name=searchProducts", "Value=Search", ENDITEM,
		"Name=_sourcePage", "Value={_sourcePage_1}", ENDITEM,
		"Name=__fp", "Value={__fp_1}", ENDITEM,
		LAST);

	lr_think_time(4);

/*Correlation comment - Do not change!  Original value='EST-20' Name ='workingItemId' Type ='ResponseBased'*/
	web_reg_save_param_regexp(
		"ParamName=workingItemId",
		"RegExp=itemId=(.*?)\">EST-20",
		SEARCH_FILTERS,
		"Scope=Body",
		"IgnoreRedirections=No",
		LAST);

	web_url("Fresh Water fish from China",
		"URL=http://localhost:8080/jpetstore/actions/Catalog.action?viewProduct=&productId={productId}",
		"TargetFrame=",
		"Resource=0",
		"RecContentType=text/html",
		"Referer=http://localhost:8080/jpetstore/actions/Catalog.action",
		"Snapshot=t272.inf",
		"Mode=HTML",
		LAST);
	check_response_error("T02_Search");  
	lr_end_transaction("T02_Search",LR_AUTO);

	lr_think_time(17);

	lr_start_transaction("T03_AddToCart");

/*Correlation comment - Do not change!  Original value='126_ENdosErrbNmY03matK3bjACItVcoUmbzLmKrfnjvEgFLjeewbt2ToxDn7WRaBGgVbmZfH6GdND13lPvcEucrLcsG_gQz' Name ='_sourcePage_2' Type ='ResponseBased'*/
	web_reg_save_param_attrib(
		"ParamName=_sourcePage_2",
		"TagName=input",
		"Extract=value",
		"Name=_sourcePage",
		"Type=hidden",
		SEARCH_FILTERS,
		"IgnoreRedirections=No",
		LAST);

/*Correlation comment - Do not change!  Original value='7GQq-fv1lB-5XuxGGYpEz5uw-rOJxJE7K0-F_XTLs9UmNvkVrdxaAf9TPiQP7nTN' Name ='__fp_2' Type ='ResponseBased'*/
	web_reg_save_param_attrib(
		"ParamName=__fp_2",
		"TagName=input",
		"Extract=value",
		"Name=__fp",
		"Type=hidden",
		SEARCH_FILTERS,
		"IgnoreRedirections=No",
		LAST);

	web_url("Add to Cart",
		"URL=http://localhost:8080/jpetstore/actions/Cart.action?addItemToCart=&workingItemId={workingItemId}",
		"TargetFrame=",
		"Resource=0",
		"RecContentType=text/html",
		"Referer=http://localhost:8080/jpetstore/actions/Catalog.action?viewProduct=&productId={productId}",
		"Snapshot=t273.inf",
		"Mode=HTML",
		LAST);

	web_reg_find("Text=Shopping", 
		LAST);

	lr_think_time(16);

	web_submit_data("Cart.action",
		"Action=http://localhost:8080/jpetstore/actions/Cart.action",
		"Method=POST",
		"TargetFrame=",
		"RecContentType=text/html",
		"Referer=http://localhost:8080/jpetstore/actions/Cart.action?addItemToCart=&workingItemId={workingItemId}",
		"Snapshot=t274.inf",
		"Mode=HTML",
		ITEMDATA,
		"Name={workingItemId}", "Value=2", ENDITEM,
		"Name=updateCartQuantities", "Value=Update Cart", ENDITEM,
		"Name=_sourcePage", "Value={_sourcePage_2}", ENDITEM,
		"Name=__fp", "Value={__fp_2}", ENDITEM,
		LAST);
	check_response_error("T03_AddToCart");
	lr_end_transaction("T03_AddToCart",LR_AUTO);

	lr_think_time(37);

	lr_start_transaction("T04_Checkout");

/*Correlation comment - Do not change!  Original value='Sbu4lx0Xpwq2glQhBf8aJUP31ysaNsofXcG3UkjAZfKS_X01tfJnIJTocl5-aEGUEhNsEqAnLwVrg0c6C7mIxRZ-FOr-nkj9rtd2vPl5ziM=' Name ='_sourcePage_3' Type ='ResponseBased'*/
	web_reg_save_param_attrib(
		"ParamName=_sourcePage_3",
		"TagName=input",
		"Extract=value",
		"Name=_sourcePage",
		"Type=hidden",
		SEARCH_FILTERS,
		"IgnoreRedirections=No",
		LAST);

/*Correlation comment - Do not change!  Original value='ugvF7YZYFCjjYJurvBx5VQUutP2VkIvFsTIYzlXLSVmX4RtRnc2-rRCT5Bk1Yw5uRQnijCxoKQpimqj7gW-xb5AbUeF-T8mlVQJV4y4U_Dsp1_V1UPSmUg==' Name ='__fp_3' Type ='ResponseBased'*/
	web_reg_save_param_attrib(
		"ParamName=__fp_3",
		"TagName=input",
		"Extract=value",
		"Name=__fp",
		"Type=hidden",
		SEARCH_FILTERS,
		"IgnoreRedirections=No",
		LAST);

/*Correlation comment - Do not change!  Original value='Continue' Name ='newOrder' Type ='ResponseBased'*/
	web_reg_save_param_attrib(
		"ParamName=newOrder",
		"TagName=input",
		"Extract=value",
		"Name=newOrder",
		"Type=submit",
		SEARCH_FILTERS,
		"IgnoreRedirections=No",
		LAST);

/*Correlation comment - Do not change!  Original value='94303' Name ='order.billZip' Type ='ResponseBased'*/
	web_reg_save_param_attrib(
		"ParamName=order.billZip",
		"TagName=input",
		"Extract=value",
		"Name=order.billZip",
		"Type=text",
		SEARCH_FILTERS,
		"IgnoreRedirections=No",
		LAST);

/*Correlation comment - Do not change!  Original value='12/03' Name ='order.expiryDate' Type ='ResponseBased'*/
	web_reg_save_param_attrib(
		"ParamName=order.expiryDate",
		"TagName=input",
		"Extract=value",
		"Name=order.expiryDate",
		"Type=text",
		SEARCH_FILTERS,
		"IgnoreRedirections=No",
		LAST);

	web_url("Proceed to Checkout", 
		"URL=http://localhost:8080/jpetstore/actions/Order.action?newOrderForm=", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=text/html", 
		"Referer=http://localhost:8080/jpetstore/actions/Cart.action", 
		"Snapshot=t275.inf", 
		"Mode=HTML", 
		LAST);

	web_submit_data("Order.action",
		"Action=http://localhost:8080/jpetstore/actions/Order.action",
		"Method=POST",
		"TargetFrame=",
		"RecContentType=text/html",
		"Referer=http://localhost:8080/jpetstore/actions/Order.action?newOrderForm=",
		"Snapshot=t276.inf",
		"Mode=HTML",
		ITEMDATA,
		"Name=order.cardType", "Value=Visa", ENDITEM,
		"Name=order.creditCard", "Value=999 9999 9999 9999", ENDITEM,
		"Name=order.expiryDate", "Value={order.expiryDate}", ENDITEM,
		"Name=order.billToFirstName", "Value={F_name}", ENDITEM,
		"Name=order.billToLastName", "Value={L_name}", ENDITEM,
		"Name=order.billAddress1", "Value=901 San Antonio Road", ENDITEM,
		"Name=order.billAddress2", "Value=MS UCUP02-206", ENDITEM,
		"Name=order.billCity", "Value=Palo Alto", ENDITEM,
		"Name=order.billState", "Value=CA", ENDITEM,
		"Name=order.billZip", "Value={order.billZip}", ENDITEM,
		"Name=order.billCountry", "Value=USA", ENDITEM,
		"Name=newOrder", "Value={newOrder}", ENDITEM,
		"Name=_sourcePage", "Value={_sourcePage_3}", ENDITEM,
		"Name=__fp", "Value={__fp_3}", ENDITEM,
		LAST);

	web_url("Confirm", 
		"URL=http://localhost:8080/jpetstore/actions/Order.action?newOrder=&confirmed=true", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=text/html", 
		"Referer=http://localhost:8080/jpetstore/actions/Order.action", 
		"Snapshot=t277.inf", 
		"Mode=HTML", 
		LAST);
	check_response_error("T04_Checkout");
	lr_end_transaction("T04_Checkout",LR_AUTO);

	lr_think_time(5);

	web_url("Return to Main Menu", 
		"URL=http://localhost:8080/jpetstore/actions/Catalog.action", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=text/html", 
		"Referer=http://localhost:8080/jpetstore/actions/Order.action?newOrder=&confirmed=true", 
		"Snapshot=t278.inf", 
		"Mode=HTML", 
		LAST);

	lr_start_transaction("T05_SignOut");

	web_url("Sign Out", 
		"URL=http://localhost:8080/jpetstore/actions/Account.action?signoff=", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=text/html", 
		"Referer=http://localhost:8080/jpetstore/actions/Catalog.action", 
		"Snapshot=t279.inf", 
		"Mode=HTML", 
		LAST);
	check_response_error("T05_SignOut"); 
	lr_end_transaction("T05_SignOut",LR_AUTO);

	return 0;
}